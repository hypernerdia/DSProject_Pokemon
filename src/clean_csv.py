import csv
from pathlib import Path

base = Path("../data_scripts")
src = base / "capsules_100k.csv"
bak = base / "capsules_100k.bak.csv"
tmp = base / "capsules_100k_clean.csv"

if not bak.exists():
    bak.write_bytes(src.read_bytes())

with open(bak, "r", encoding="utf-8", errors="replace") as fin, open(tmp, "w", encoding="utf-8", newline="") as fout:
    w = csv.writer(fout)
    header = fin.readline().rstrip("\r\n").split(",")
    w.writerow(header)
    for line in fin:
        parts = line.rstrip("\r\n").split(",")
        if len(parts) < 7:
            continue
        cid = parts[0]
        tail = parts[-5:]
        phrase = ",".join(parts[1:-5])
        w.writerow([cid, phrase, *tail])

tmp.replace(src)
print("Cleaned", src)
