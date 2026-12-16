#!/usr/bin/env bash
set -e

SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
cd "$SCRIPT_DIR"

CACHE_DIR=".build_cache"
FORCE=0
if [[ "${1:-}" == "--force" || "${1:-}" == "-f" ]]; then
  FORCE=1
  rm -rf "$CACHE_DIR"
fi
mkdir -p "$CACHE_DIR"

# Usa GNU GCC (se installato, es. Homebrew su macOS)
if [[ -z "${CXX:-}" ]]; then
  for cand in g++-16 g++-15 g++-14 g++-13 g++-12 \
              /opt/homebrew/bin/g++-16 /opt/homebrew/bin/g++-15 \
              /opt/homebrew/bin/g++-14 /opt/homebrew/bin/g++-13 \
              /usr/local/bin/g++-16 /usr/local/bin/g++-15 \
              /usr/local/bin/g++-14 /usr/local/bin/g++-13; do
    if command -v "$cand" >/dev/null 2>&1; then
      CXX="$cand"
      break
    fi
  done
  CXX="${CXX:-g++}"
fi

# Invalida cache se e' cambiato il compilatore
if [[ ! -f "$CACHE_DIR/cxx" || "$(cat "$CACHE_DIR/cxx")" != "$CXX" ]]; then
  rm -rf "$CACHE_DIR"
  mkdir -p "$CACHE_DIR"
  printf '%s' "$CXX" > "$CACHE_DIR/cxx"
fi

TMP_HASHES="$(mktemp "$CACHE_DIR/hashes.XXXXXX")"
LATEX_OUT="$(mktemp -d "$CACHE_DIR/t.XXXXXX")"
cleanup() {
  rm -rf "$TMP_HASHES" "$LATEX_OUT"
}
trap cleanup EXIT

md5_short() {
  if command -v md5sum >/dev/null 2>&1; then
    md5sum | cut -c-6
  else
    md5 -q | cut -c-6
  fi
}

echo "=== 1. Check sintassi C++ + Hash ($CXX) ==="
compiled=0
skipped=0

while IFS= read -r f; do
  f="${f#./}"
  cache_file="$CACHE_DIR/${f//\//__}.cache"

  if [[ "$f" == code/contest/* ]]; then
    if [[ $FORCE -eq 0 && -f "$cache_file" && ! "$f" -nt "$cache_file" ]]; then
      skipped=$((skipped + 1))
      continue
    fi
    echo "Compilo $f..."
    "$CXX" -std=c++20 -fsyntax-only -Wall -Wextra -Wshadow "$f"
    printf 'OK\n' > "$cache_file"
    compiled=$((compiled + 1))
  else
    if [[ $FORCE -eq 0 && -f "$cache_file" && ! "$f" -nt "$cache_file" \
          && ! "code/contest/template.hpp" -nt "$cache_file" ]]; then
      h="$(cat "$cache_file")"
      printf '\\trdsetHash{%s}{%s}\n' "$f" "$h" >> "$TMP_HASHES"
      skipped=$((skipped + 1))
      continue
    fi
    "$CXX" -std=c++20 -fsyntax-only -Wall -Wextra -Wshadow \
      -include code/contest/template.hpp "$f"
    h=$("$CXX" -E -dD -P -fpreprocessed -x c++ "$f" | tr -d '[:space:]' | md5_short)
    echo "Compilo $f [$h]..."
    printf '%s\n' "$h" > "$cache_file"
    printf '\\trdsetHash{%s}{%s}\n' "$f" "$h" >> "$TMP_HASHES"
    compiled=$((compiled + 1))
  fi
done < <(find code -name "*.cpp" | sort)

if [[ ! -f hashes.tex ]] || ! cmp -s "$TMP_HASHES" hashes.tex; then
  mv -f "$TMP_HASHES" hashes.tex
fi

echo "C++: $compiled compilati, $skipped invariati (cache)."

echo "=== 2. Compilazione PDF (3 passaggi per indice e header) ==="
run_latex() {
  if ! pdflatex -interaction=nonstopmode -halt-on-error \
       -output-directory="$LATEX_OUT" -jobname=trd main.tex > /dev/null; then
    echo "ERRORE LaTeX:"
    grep -a -A 5 "^!" "$LATEX_OUT/trd.log" || tail -n 20 "$LATEX_OUT/trd.log"
    exit 1
  fi
}
run_latex
run_latex
run_latex

pages_info=""
if command -v pdfinfo >/dev/null 2>&1; then
  pages_info="$(pdfinfo "$LATEX_OUT/trd.pdf" | grep Pages || true)"
fi
if [[ -z "$pages_info" ]]; then
  pages_info="$(tr -d '\r\n' < "$LATEX_OUT/trd.log" | grep -oE 'Output written on [^()]*\.pdf \([0-9]+ pages?' | sed 's/.*(\([0-9]*\) page.*/Pages: \1/' || true)"
fi

mv -f "$LATEX_OUT/trd.pdf" main.pdf

echo "=== 3. Conteggio pagine ==="
if [[ -n "$pages_info" ]]; then
  echo "$pages_info"
else
  echo "Apri main.pdf per controllare le pagine (max 25)."
fi
