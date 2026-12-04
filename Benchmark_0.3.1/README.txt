8.0 Benchmarking and Performance Evaluation

Measured 5 December 2026 using supplied 0.3.1 code.
Synthetic data only, with 50/100/200 documents of 2,000 words each.
Both methods use identical tokenization, unique query terms, frequency scores
and complete ranked output. All 24 result-list comparisons passed.

Documents   Linear ms/query   Indexed ms/query   Speedup
       50          0.692806           0.000535   1294.7x
      100          1.396635           0.000713   1958.0x
      200          2.796026           0.001094   2554.9x

Method: Windows x64, GCC 16.2.0, C17 -O2. Eight queries, five rounds,
30 linear calls and 30,000 indexed calls per query per round. Alternating
method order. QueryPerformanceCounter wall-clock timing includes scoring,
sorting and timer overhead, excluding document loading and console output.
measurements.csv retains all original round-level measurements and metrics.

Synthetic relevance rules: topic queries use doc_id % 5 == 0;
common uses all documents; geothermal uses doc_id % 17 == 0.
quantumbanana has no relevant documents.
P@5 = relevant in first 5 / 5.
R@10 = relevant in first 10 / all relevant.
RR = 1 / rank of first relevant result.
Exclude the no-relevant-document query from mean quality metrics.
At 200 documents, mean P@5 = 1, mean R@10 = 0.3048, MRR = 1.

The index avoids retokenizing documents per query. Common terms traverse
longer posting lists. Index memory and construction cost increase with
posting count. At 200 documents: load 22.725 ms, build 86.6664 ms,
index storage estimate 2,087,540 bytes, resident payload 6,236,492 bytes.
Build/load times are single observations. Storage excludes allocator and
runtime overhead. The small, regular synthetic vocabulary and warm repeated
queries limit generalization. Prescribed/hidden corpus results remain pending.

Reproduce on Windows:
1. python generate_corpus.py
2. gcc -std=c17 -O2 -Wall -Wextra -Wpedantic benchmark.c -o benchmark.exe
3. benchmark.exe collection_50.txt > run_50.csv 2> meta_50.txt
   Repeat for collection_100.txt and collection_200.txt.
The generator recreates the data and relevance-rule file after extraction.
The benchmark prints metadata to stderr and per-round measurements to stdout.
SourceCode.c is the supplied 0.3.1 program. benchmark.c adds the linear
baseline, correctness comparisons and measurements. The packaged CSV records
the earlier measurement run; rerun values will vary with machine activity.
