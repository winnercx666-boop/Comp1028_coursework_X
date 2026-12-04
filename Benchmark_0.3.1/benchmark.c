#define main coursework_menu_main
#include "SourceCode.c"
#undef main
#include <windows.h>

static volatile size_t checksum;
static double now_ms(void) {
    LARGE_INTEGER n,f;
    QueryPerformanceCounter(&n);
    QueryPerformanceFrequency(&f);
    return 1000.0 * (double)n.QuadPart / (double)f.QuadPart;
}
static size_t linear_search(SearchIndex *index, const char *query, SearchResult *results) {
    char terms[512][MAX_TERM_BYTES+1], word[MAX_TERM_BYTES+1];
    size_t term_count=0,n=0;
    const char *cursor=query;
    while(next_word(&cursor,word)) {
        size_t j=0;
        while(j<term_count && strcmp(terms[j],word)) ++j;
        if(j==term_count) strcpy(terms[term_count++],word);
    }
    for(size_t id=0;id<index->doc_count;++id) {
        size_t score=0;
        cursor=index->documents[id].content;
        while(next_word(&cursor,word))
            for(size_t j=0;j<term_count;++j)
                if(!strcmp(word,terms[j])) { ++score; break; }
        if(score) results[n++]=(SearchResult){(int)id,score};
    }
    qsort(results,n,sizeof *results,compare_results);
    return n;
}
static int relevant(int doc,const char *query) {
    if(strstr(query,"quantumbanana")) return 0;
    if(!strcmp(query,"common")) return 1;
    if(!strcmp(query,"geothermal")) return doc%17==0;
    if(strstr(query,"solar") || strstr(query,"renewable") || strstr(query,"energy"))
        return doc%5==0;
    return 0;
}
int main(int argc,char **argv) {
    if(argc!=2) return 1;
    const char *queries[]={"renewable","common","geothermal","renewable energy",
        "quantumbanana","renewable-energy","energy energy","solar"};
    SearchIndex *index=malloc(sizeof *index);
    SearchResult *linear_results=malloc(MAX_DOCUMENTS*sizeof *linear_results),*indexed_results=malloc(MAX_DOCUMENTS*sizeof *indexed_results);
    char error[512];
    if (!index || !linear_results || !indexed_results) {
        free(index);
        free(linear_results);
        free(indexed_results);
        return 2;
    }
    index_init(index);
    double t=now_ms();
    if(!collection_load(index,argv[1],error,sizeof error)) {fprintf(stderr,"%s",error);return 3;}
    double load=now_ms()-t;
    t=now_ms();
    if(!index_build(index)) return 4;
    double build=now_ms()-t;
    size_t bytes=sizeof *index;
    for(size_t id=0;id<index->doc_count;++id) bytes+=strlen(index->documents[id].content)+1;
    size_t index_bytes=sizeof index->buckets;
    for(size_t h=0;h<INDEX_BUCKETS;++h)
        for(Term *term=index->buckets[h];term;term=term->next) {
            size_t extra=sizeof *term+strlen(term->word)+1;
            bytes += extra;
            index_bytes += extra;
            for(Posting *p=term->postings;p;p=p->next) {bytes+=sizeof *p;index_bytes+=sizeof *p;}
        }
    fprintf(stderr,"META,%zu,%zu,%zu,%zu,%.6f,%.6f,%zu,%zu\n",
        index->doc_count,index->total_terms,index->term_count,index->posting_count,load,build,bytes,index_bytes);
    puts("documents,query,method,round,repetitions,mean_ms,max_call_ms,matches,p5,r10,reciprocal_rank");
    for(size_t query_id=0;query_id<8;++query_id) {
        size_t linear_count=linear_search(index,queries[query_id],linear_results), indexed_count=index_search(index,queries[query_id],indexed_results,MAX_DOCUMENTS);
        if(linear_count!=indexed_count) return 5;
        for(size_t j=0;j<linear_count;++j)
            if(linear_results[j].docId!=indexed_results[j].docId || linear_results[j].score!=indexed_results[j].score) return 6;
        size_t relevant_count=0,relevant_top5=0,relevant_top10=0;
        double reciprocal_rank=0;
        for(size_t id=0;id<index->doc_count;++id) relevant_count+=relevant((int)id,queries[query_id]);
        for(size_t j=0;j<indexed_count;++j) if(relevant(indexed_results[j].docId,queries[query_id])) {
            if(j<5) ++relevant_top5;
            if(j<10) ++relevant_top10;
            if(!reciprocal_rank) reciprocal_rank=1.0/(j+1);
        }
        for(int round=0;round<5;++round) for(int turn=0;turn<2;++turn) {
            int method=(round+turn)%2;
            int repetitions=method?30000:30;
            double max_call=0;
            t=now_ms();
            for(int repeat=0;repeat<repetitions;++repeat) {
                double start=now_ms();
                size_t n=method?index_search(index,queries[query_id],indexed_results,MAX_DOCUMENTS):linear_search(index,queries[query_id],linear_results);
                double elapsed=now_ms()-start;
                if(elapsed>max_call) max_call=elapsed;
                checksum+=n;
            }
            double elapsed=now_ms()-t;
            printf("%zu,%s,%s,%d,%d,%.9f,%.9f,%zu,%.6f,%.6f,%.6f\n",
                index->doc_count,queries[query_id],method?"index":"linear",round,repetitions,
                elapsed/repetitions,max_call,linear_count,relevant_top5/5.0,relevant_count?(double)relevant_top10/relevant_count:0,reciprocal_rank);
        }
    }
    index_free(index);
    free(index);
    free(linear_results);
    free(indexed_results);
    return 0;
}

