#!/usr/bin/env bash
set -euo pipefail
SRC="${1:-$HOME/.config/boekhouden-sks-app/app.db}"
DST="${2:-projects/visual-boekhouden-sks/sks-copy.db}"
mkdir -p "$(dirname "$DST")"
rm -f "$DST"
sqlite3 "$DST" "
ATTACH '$SRC' AS src;
CREATE TABLE grootboekrekening (id INTEGER PRIMARY KEY, code TEXT NOT NULL, naam TEXT NOT NULL, categorie TEXT NOT NULL, actief INTEGER NOT NULL);
INSERT INTO grootboekrekening SELECT id, code, naam, categorie, actief FROM src.grootboekrekening;
CREATE TABLE journaalpost (id INTEGER PRIMARY KEY, boekjaar_id INTEGER NOT NULL, datum TEXT NOT NULL, omschrijving TEXT NOT NULL, bron TEXT NOT NULL, status TEXT NOT NULL);
INSERT INTO journaalpost SELECT id, boekjaar_id, datum, omschrijving, bron, status FROM src.journaalpost;
CREATE TABLE journaalregel (id INTEGER PRIMARY KEY, journaalpost_id INTEGER NOT NULL, rekening_id INTEGER NOT NULL, debet INTEGER NOT NULL, credit INTEGER NOT NULL);
INSERT INTO journaalregel SELECT id, journaalpost_id, rekening_id, debet, credit FROM src.journaalregel;
DETACH src;
"
echo "Synced clean bsqlite copy -> $DST"
