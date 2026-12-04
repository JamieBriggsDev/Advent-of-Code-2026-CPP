#!/usr/bin/env bash
# Downloads any missing Puzzle Inputs, e.g. after pulling Days scaffolded on another machine.
#
#   scripts/fetch-inputs.sh          every Day that has a cpp/dayNN folder
#   scripts/fetch-inputs.sh 4 5      just these Days
#
# Needs your adventofcode.com session cookie (AOC_SESSION or .aoc-session, see README).
# Inputs already in input/ are never re-fetched, and locked puzzles are skipped.
set -euo pipefail

LAST_DAY=12

root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

die() { echo "error: $*" >&2; exit 1; }

# shellcheck source=lib/aoc-input.sh
source "$root/scripts/lib/aoc-input.sh"

[[ -n "$(aoc_year)" ]] || die "couldn't read AOC_YEAR from CMakeLists.txt"
[[ -n "$(aoc_session)" ]] || die "no session configured: put your adventofcode.com 'session' cookie in .aoc-session or AOC_SESSION (see README)"

days=()
if (( $# > 0 )); then
  for arg in "$@"; do
    [[ "$arg" =~ ^[0-9]+$ ]] || die "usage: scripts/fetch-inputs.sh [day 1-$LAST_DAY ...]"
    d=$((10#$arg))
    (( d >= 1 && d <= LAST_DAY )) || die "day must be 1-$LAST_DAY, got $d"
    days+=("$d")
  done
else
  for dir in "$root"/cpp/day[0-9][0-9]; do
    [[ -d "$dir" ]] || continue
    days+=("$((10#${dir##*/day}))")
  done
  (( ${#days[@]} > 0 )) || die "no cpp/dayNN folders found; pass day numbers explicitly"
fi

downloaded=0 cached=0 failed=0 locked=0
for day in "${days[@]}"; do
  rc=0
  aoc_download_input "$day" || rc=$?
  case $rc in
    0) downloaded=$((downloaded + 1)) ;;
    2) cached=$((cached + 1)) ;;
    4) locked=$((locked + 1)) ;;
    *) failed=$((failed + 1))
       # A failure is almost always an expired cookie; don't hammer the server with the rest.
       break ;;
  esac
  # Be polite to adventofcode.com between real requests.
  (( rc == 0 )) && sleep 1
done

echo
echo "Done: $downloaded downloaded, $cached already cached, $locked not unlocked yet, $failed failed."
(( failed == 0 ))
