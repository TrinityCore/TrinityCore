#!/usr/bin/env bash
# content-gap-triage.sh — run sql/tools/content_gap_triage.sql against the live
# `world` DB in the Docker stack and save a timestamped report.
#
# Usage:
#   scripts/content-gap-triage.sh              # all reports (phase = per-zone histogram)
#   scripts/content-gap-triage.sh --zone 14    # + per-spawn phase detail for zone 14
#
# Overridable via env (defaults suit the compose stack in this repo):
#   TC_DB_SERVICE   docker compose service name for MySQL   (default: db)
#   TC_DB_USER      MySQL user                              (default: trinity)
#   TC_DB_PASS      MySQL password                          (default: trinity)
#   TC_DB_NAME      world database name                     (default: world)
# If your creds differ, e.g.:  TC_DB_USER=root TC_DB_PASS=secret scripts/content-gap-triage.sh
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
SQL="$ROOT/sql/tools/content_gap_triage.sql"

TC_DB_SERVICE="${TC_DB_SERVICE:-db}"
TC_DB_USER="${TC_DB_USER:-trinity}"
TC_DB_PASS="${TC_DB_PASS:-trinity}"
TC_DB_NAME="${TC_DB_NAME:-world}"

ZONE=""
[[ "${1:-}" == "--zone" && -n "${2:-}" ]] && ZONE="$2"

OUTDIR="$ROOT/scratch"
mkdir -p "$OUTDIR"
STAMP="$(date +%Y%m%d_%H%M%S)"
OUT="$OUTDIR/content-gap-report_${STAMP}${ZONE:+_zone$ZONE}.txt"

# Prepend the @zone setter when a zone is requested; then the analysis script.
PRELUDE=""
[[ -n "$ZONE" ]] && PRELUDE="SET @zone = ${ZONE};"

echo "Running content-gap triage against ${TC_DB_SERVICE}/${TC_DB_NAME}${ZONE:+ (zone $ZONE)} ..."
cd "$ROOT"   # docker-compose.yml lives at the repo root
{ [[ -n "$PRELUDE" ]] && echo "$PRELUDE"; cat "$SQL"; } \
  | docker compose exec -T "$TC_DB_SERVICE" \
      mysql -u"$TC_DB_USER" -p"$TC_DB_PASS" --table "$TC_DB_NAME" \
  | tee "$OUT"

echo
echo "Saved: $OUT"
echo "Tip:   the SUMMARY block at the top sizes each tier; work Tier A first."
