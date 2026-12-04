from pathlib import Path
import random
root=Path(__file__).resolve().parent
vocab=["".join(chr(97+(i//(26**j))%26) for j in range(4)) for i in range(500)]
topics=[["renewable","energy","solar"],["football","team","goal"],
        ["computer","software","program"],["health","doctor","medicine"],["travel","train","hotel"]]
for count in (50,100,200):
    folder=root/"corpus"/str(count)
    folder.mkdir(parents=True,exist_ok=True)
    paths=[]
    for i in range(count):
        rng=random.Random(1028+i)
        words=["common"]*100+topics[i%5]*100
        if i%17==0: words+=["geothermal"]*7
        words += [rng.choice(vocab) for _ in range(2000-len(words))]
        rng.shuffle(words)
        p=folder/f"doc_{i:04d}.txt"
        p.write_text(" ".join(words)+"\n",encoding="ascii")
        paths.append(p.as_posix())
    (root/f"collection_{count}.txt").write_text("\n".join(paths)+"\n",encoding="utf-8")
(root/"queries_and_qrels.txt").write_text(
"Synthetic relevance rules, zero-based document IDs\n"
"renewable / renewable energy / renewable-energy / energy energy / solar: doc_id % 5 == 0\n"
"common: all documents\ngeothermal: doc_id % 17 == 0\nquantumbanana: no relevant documents\n"
"These labels are designed into the generated corpus and do not measure real-world retrieval quality.\n",encoding="utf-8")
