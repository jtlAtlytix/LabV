# sanitize_and_extract_params.py
import argparse, json, re, sys, os, csv, glob
from pathlib import Path

def sanitize_json_text(txt: str) -> str:
    # 1) Fjern trailing commas: ", }" eller ", ]"
    txt = re.sub(r',(\s*[\}\]])', r'\1', txt)

    # 2) Escape kun kontroltegn inde i strenge
    out, in_str, esc = [], False, False
    for ch in txt:
        if esc:
            out.append(ch); esc = False; continue
        if ch == '\\':
            out.append(ch); esc = True; continue
        if ch == '"':
            out.append(ch); in_str = not in_str; continue
        if in_str:
            code = ord(ch)
            if ch == '\n': out.append('\\n'); continue
            if ch == '\r': out.append('\\r'); continue
            if ch == '\t': out.append('\\t'); continue
            if code < 0x20: out.append('\\u%04x' % code); continue
        out.append(ch)
    return ''.join(out)

def extract_params(node, acc, enhedstype, hardware_id):
    if isinstance(node, dict):
        if "RegisterId" in node and "Name" in node:
            rid = node.get("RegisterId")
            name = node.get("Name")
            helptext = node.get("HelpText", "")
            unit = node.get("Unit", "")
            minv = node.get("MinValue", "")
            maxv = node.get("MaxValue", "")
            val = node.get("Value", "")
            spec = node.get("SpecialCase", "")
            acc.append({
                "Enhedstype": enhedstype,
                "HardwareID": hardware_id,
                "Parameter ID": rid,
                "ParameterNavn": name,
                "Enhed": unit,
                "Min": minv,
                "Max": maxv,
                "Default/Værdi": val,
                "SpecialCase": spec,
                "Beskrivelse": f"{helptext}"
            })
        for v in node.values():
            extract_params(v, acc, enhedstype, hardware_id)
    elif isinstance(node, list):
        for x in node:
            extract_params(x, acc, enhedstype, hardware_id)

def process_one(path: Path, outdir: Path, params_outdir: Path):
    raw = path.read_bytes().decode("utf-8", errors="replace")
    clean_text = sanitize_json_text(raw)
    data = json.loads(clean_text)  # vil fejle hvis andet end ovenstående er galt

    hw = data.get("Name") or path.stem
    enhedstype = hw

    # gem renset json
    outdir.mkdir(parents=True, exist_ok=True)
    clean_path = outdir / f"{path.stem}_clean.json"
    with clean_path.open("w", encoding="utf-8") as f:
        json.dump(data, f, ensure_ascii=False, indent=2)

    # udtræk parametre
    params = []
    extract_params(data, params, enhedstype, hw)

    # skriv CSV
    params_outdir.mkdir(parents=True, exist_ok=True)
    csv_path = params_outdir / f"{path.stem}_params.csv"
    with csv_path.open("w", newline="", encoding="utf-8-sig") as f:
        w = csv.DictWriter(f, fieldnames=[
            "Enhedstype","HardwareID","Parameter ID","ParameterNavn",
            "Enhed","Min","Max","Default/Værdi","SpecialCase","Beskrivelse"
        ])
        w.writeheader()
        # sortér stabilt efter register-id
        params_sorted = sorted(params, key=lambda r: (str(r["HardwareID"]), r["Parameter ID"] if r["Parameter ID"] is not None else 99999))
        w.writerows(params_sorted)

    print(f"✔ Clean:   {clean_path}")
    print(f"✔ Params:  {csv_path}  (antal: {len(params_sorted)})")

def main():
    ap = argparse.ArgumentParser(description="Sanitize LVC JSON and extract parameter tables.")
    ap.add_argument("--in", dest="in_patterns", nargs="+", required=True,
                    help="Én eller flere filnavne eller glob-mønstre, fx *.json")
    ap.add_argument("--outdir", default="./_clean", help="Mappe til rensede JSON-filer")
    ap.add_argument("--params-out", default="./_params", help="Mappe til parametertabeller (CSV)")
    args = ap.parse_args()

    outdir = Path(args.outdir)
    params_outdir = Path(args.params_out)

    # udvid glob-mønstre til faktiske filer
    files = []
    for pattern in args.in_patterns:
        files.extend(glob.glob(pattern))

    if not files:
        print("Ingen filer matchede dine --in mønstre.")
        sys.exit(1)

    for f in files:
        p = Path(f)
        if p.is_file():
            try:
                process_one(p, outdir, params_outdir)
            except json.JSONDecodeError as e:
                print(f"✖ JSON fejl i {p}: {e}")
            except Exception as e:
                print(f"✖ Fejl i {p}: {e}")
        else:
            print(f"(springer over, ikke en fil): {p}")

if __name__ == "__main__":
    main()
