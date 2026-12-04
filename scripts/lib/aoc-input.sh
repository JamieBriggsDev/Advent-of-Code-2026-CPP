# Shared Puzzle Input download, sourced by new-day.sh and fetch-inputs.sh. Not meant to be run.
#
# Expects `root` (the repo root) to be set by the caller. Provides:
#   aoc_year              the event year from CMakeLists.txt (set(AOC_YEAR ...))
#   aoc_session           the session cookie from AOC_SESSION or .aoc-session ("" if none)
#   aoc_download_input D  downloads Day D's Puzzle Input into input/dayNN.txt
#
# aoc_download_input never overwrites a cached input and never asks before the puzzle unlocks.
# Return codes: 0 downloaded, 1 failed, 2 already cached, 3 no session, 4 not unlocked yet.

aoc_year() {
  sed -n 's/^set(AOC_YEAR \([0-9]\{4\}\)).*/\1/p' "$root/CMakeLists.txt"
}

aoc_session() {
  local session="${AOC_SESSION:-}"
  if [[ -z "$session" && -f "$root/.aoc-session" ]]; then
    session="$(tr -d '[:space:]' < "$root/.aoc-session")"
  fi
  printf '%s' "$session"
}

# AoC asks automated tools to identify themselves; default to this repo's public URL.
aoc_user_agent() {
  if [[ -n "${AOC_USER_AGENT:-}" ]]; then
    printf '%s' "$AOC_USER_AGENT"
    return
  fi
  local remote
  remote="$(git -C "$root" remote get-url origin 2>/dev/null || true)"
  remote="${remote%.git}"
  remote="${remote/git@github.com:/https://github.com/}"
  printf '%s (scripts/%s)' "${remote:-advent-of-code-cpp}" "$(basename "$0")"
}

aoc_download_input() {
  local day=$((10#$1))
  local nn year input_file manual_hint session unlock
  nn=$(printf '%02d' "$day")
  year="$(aoc_year)"
  input_file="$root/input/day$nn.txt"
  manual_hint="Paste your Puzzle Input from https://adventofcode.com/$year/day/$day/input into input/day$nn.txt"

  if [[ -s "$input_file" ]]; then
    echo "Puzzle Input already cached at input/day$nn.txt"
    return 2
  fi

  session="$(aoc_session)"
  if [[ -z "$session" ]]; then
    echo "No session configured (AOC_SESSION or .aoc-session), skipping download."
    echo "$manual_hint"
    return 3
  fi

  # Puzzles unlock at midnight US Eastern (UTC-5) = 05:00 UTC.
  # GNU date uses -d, BSD/macOS date uses -j -f.
  if unlock=$(date -u -d "$year-12-$nn 05:00:00" +%s 2>/dev/null) ||
     unlock=$(date -u -j -f '%Y-%m-%d %H:%M:%S' "$year-12-$nn 05:00:00" +%s 2>/dev/null); then
    if (( $(date -u +%s) < unlock )); then
      echo "Day $day hasn't unlocked yet, skipping download. Re-run after it unlocks, or:"
      echo "$manual_hint"
      return 4
    fi
  fi

  mkdir -p "$root/input"

  # Pass the cookie via a temp header file so it never appears in the process list.
  local header_file tmp_input status
  header_file="$(mktemp)"
  tmp_input="$(mktemp)"
  printf 'Cookie: session=%s\n' "$session" > "$header_file"

  status=$(curl -sS -o "$tmp_input" -w '%{http_code}' \
    -A "$(aoc_user_agent)" -H "@$header_file" \
    "https://adventofcode.com/$year/day/$day/input") || status="curl-failed"
  rm -f "$header_file"

  if [[ "$status" == "200" ]]; then
    mv "$tmp_input" "$input_file"
    echo "Downloaded Puzzle Input to input/day$nn.txt"
    return 0
  fi

  rm -f "$tmp_input"
  echo "Download failed (HTTP $status). Your session cookie has probably expired:" >&2
  echo "copy a fresh 'session' cookie from adventofcode.com into .aoc-session." >&2
  echo "$manual_hint" >&2
  return 1
}
