#!/usr/bin/env bash
# cj - "C++ journey": one git repo for all your practice projects, synced to GitHub.
#
#   cj new <name>      create a project folder inside the repo, commit, push
#   cj save [message]  commit everything that changed and push
#   cj log             add today's entry to LOG.md, open it, then save
#   cj watch           auto-save after changes go quiet (Ctrl+C to stop)
#
# Settings (optional, put in ~/.bashrc):
#   CJ_ROOT        repo location             (default ~/cpp-journey)
#   CJ_REPO        GitHub repo name          (default cpp-journey)
#   CJ_VISIBILITY  private | public          (default private)
#   CJ_QUIET       seconds of quiet before an auto-save in watch mode (default 120)
set -euo pipefail

ROOT="${CJ_ROOT:-$HOME/cpp-journey}"
REPO_NAME="${CJ_REPO:-cpp-journey}"
VISIBILITY="${CJ_VISIBILITY:-private}"
QUIET_SECS="${CJ_QUIET:-120}"
# Paths watch mode ignores: git internals, clangd cache, build output, editor temp files
IGNORE_RE='(/\.git/|/\.cache/|/app$|\.o$|\.swp$|~$|/4913$)'

die()  { echo "cj: $*" >&2; exit 1; }
warn() { echo "cj: $*" >&2; }

usage() {
    sed -n '2,7p' "$0" | sed 's/^# \{0,1\}//'
    exit 1
}

check_identity() {
    git config user.name >/dev/null && git config user.email >/dev/null ||
        die "set your git identity first:
  git config --global user.name \"Your Name\"
  git config --global user.email \"you@example.com\""
}

# Create the journey repo (once) with shared clangd/format config at the root.
# clangd looks in parent folders, so every project inside inherits these.
ensure_root() {
    [[ -d "$ROOT/.git" ]] && return 0
    check_identity
    mkdir -p "$ROOT"
    cd "$ROOT"
    git init -q -b main

    cat > compile_flags.txt <<'EOF'
-std=c++23
-Wall
-Wextra
-Wpedantic
EOF

    cat > .clangd <<'EOF'
Diagnostics:
  ClangTidy:
    Add: [bugprone-*, performance-*, modernize-*]
    Remove: [modernize-use-trailing-return-type]
EOF

    cat > .clang-format <<'EOF'
BasedOnStyle: LLVM
IndentWidth: 4
ColumnLimit: 100
EOF

    cat > .gitignore <<'EOF'
app
*.o
.cache/
*.swp
EOF

    cat > README.md <<'EOF'
# C++ Journey

Working through *Programming: Principles and Practice Using C++* (3rd ed.)
toward a single-writer inventory engine with a write-ahead log.

Each folder is one project or milestone. See [LOG.md](LOG.md) for session notes.
EOF

    printf '# Learning Log\n' > LOG.md

    git add -A
    git commit -q -m "Start C++ journey"
    echo "cj: created repo at $ROOT"
}

# Make sure there is a GitHub remote; create the repo with gh if possible.
ensure_remote() {
    cd "$ROOT"
    git remote get-url origin >/dev/null 2>&1 && return 0
    if command -v gh >/dev/null 2>&1 && gh auth status >/dev/null 2>&1; then
        if gh repo create "$REPO_NAME" "--$VISIBILITY" --source=. --remote=origin --push; then
            return 0
        fi
        warn "could not create GitHub repo '$REPO_NAME' (does it already exist?)"
        return 1
    fi
    warn "committed locally only. To sync to GitHub: install gh, run 'gh auth login', then 'cj save'."
    return 1
}

save() {
    local msg="${1:-}"
    cd "$ROOT"
    git add -A
    if git diff --cached --quiet; then
        echo "cj: nothing new to save"
        return 0
    fi
    if [[ -z "$msg" ]]; then
        local n files
        n=$(git diff --cached --name-only | wc -l)
        files=$(git diff --cached --name-only | head -3 | paste -sd ' ' -)
        msg="$(date '+%F %H:%M') $files"
        if (( n > 3 )); then msg+=" (+$((n - 3)) more)"; fi
    fi
    git commit -q -m "$msg"
    echo "cj: committed: $msg"
    if ensure_remote; then
        git push -q -u origin HEAD || warn "push failed (offline?) - it will go up with the next save"
    fi
}

cmd_new() {
    local name="$1"
    [[ "$name" =~ ^[A-Za-z0-9._-]+$ ]] || die "project name may only use letters, digits, . _ -"
    ensure_root
    local dir="$ROOT/$name"
    [[ -e "$dir" ]] && die "'$name' already exists in $ROOT"
    mkdir -p "$dir"

    cat > "$dir/Makefile" <<'EOF'
CXX      := g++
CXXFLAGS := -std=c++23 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined
TARGET   := app
SRC      := $(wildcard *.cpp)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

debug: $(TARGET)
	gdb ./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: run debug clean
EOF

    cat > "$dir/main.cpp" <<'EOF'
#include <iostream>

int main()
{
    std::cout << "Hello, systems.\n";
    return 0;
}
EOF

    save "New project: $name"
    echo "cj: ready -> cd $dir && make run"
}

cmd_log() {
    ensure_root
    printf '\n## %s\n- **Chapter:**\n- **Built:**\n- **Confused by:**\n- **Enjoyed:**\n- **Next step:**\n' \
        "$(date +%F)" >> "$ROOT/LOG.md"
    "${EDITOR:-nvim}" + "$ROOT/LOG.md"
    save "Log: $(date +%F)"
}

cmd_watch() {
    command -v inotifywait >/dev/null 2>&1 ||
        die "watch needs inotify-tools:  sudo apt install inotify-tools"
    ensure_root
    local events=(-e close_write -e create -e delete -e move)
    echo "cj: watching $ROOT - auto-saves after ${QUIET_SECS}s without changes. Ctrl+C to stop."
    while true; do
        # Block until something changes...
        inotifywait -r -qq "${events[@]}" --exclude "$IGNORE_RE" "$ROOT" || true
        # ...then keep waiting until nothing has changed for QUIET_SECS.
        while inotifywait -r -qq -t "$QUIET_SECS" "${events[@]}" --exclude "$IGNORE_RE" "$ROOT"; do :; done
        save "" || warn "save failed; still watching"
    done
}

case "${1:-}" in
    new)   [[ $# -eq 2 ]] || usage; cmd_new "$2" ;;
    save)  shift; ensure_root; save "$*" ;;
    log)   cmd_log ;;
    watch) cmd_watch ;;
    *)     usage ;;
esac
