#!/bin/sh
# Builds the mod DLL (32 bit, no CRT, no Windows SDK) with clang + lld-link.
# Needs LLVM for Windows and Git Bash (or another POSIX shell with awk and cygpath).
# Usage: sh build.sh                              output: build/
#        LLVM="/c/path/to/LLVM/bin" sh build.sh   other LLVM folder
# Import libs come from the IMP lines of the source, grouped by the
# "/* ---- kernel32|user32|gdi32 ---- */" comments; exports.def comes from the
# "/* ---- exports.def ----" comment block at the end of the source.
set -e
NAME=wrgfx
DLL=dsound.dll
LLVM="${LLVM:-/c/Program Files/LLVM/bin}"
ROOT="$(cygpath -m "$(cd "$(dirname "$0")" && pwd)")"
export MSYS_NO_PATHCONV=1
SRC="$ROOT/src/$NAME.c"
OUT="$ROOT/build"
mkdir -p "$OUT"

# exports.def
awk '/^\/\* ---- exports.def ----/{f=1;next} f&&/^\*\//{f=0} f' "$SRC" > "$OUT/exports.def"

# import .def per dll (stdcall: _Name@bytes, every arg 4 bytes)
LIBS=""
for d in kernel32 user32 gdi32; do
  awk -v d="$d" '
    /^\/\* ---- [a-z0-9]+ ---- \*\//{cur=$3; next}
    cur==d && /^IMP /{
      s=$0; sub(/\(.*/,"",s); n=split(s,a,/[ *]+/); name=a[n];
      args=$0; sub(/^[^(]*\(/,"",args); sub(/\).*/,"",args);
      gsub(/[ \t]/,"",args);
      cnt=(args==""||args=="void")?0:gsub(/,/,",",args)+1;
      printf "%s@%d\n", name, cnt*4 }' "$SRC" > "$OUT/$d.lst"
  if [ -s "$OUT/$d.lst" ]; then
    { echo "LIBRARY $(echo $d | tr a-z A-Z).dll"; echo "EXPORTS"; cat "$OUT/$d.lst"; } > "$OUT/$d.def"
    "$LLVM/llvm-dlltool.exe" -m i386 -k -d "$OUT/$d.def" -l "$OUT/$d.lib"
    LIBS="$LIBS $d.lib"
  fi
done

"$LLVM/clang.exe" -target i686-pc-windows-msvc -O2 -ffreestanding -fno-builtin \
  -fno-stack-protector -mno-stack-arg-probe -c "$SRC" -o "$OUT/$NAME.obj"
cd "$OUT"
"$LLVM/lld-link.exe" /dll /nodefaultlib /entry:DllMain@12 /safeseh:no \
  /def:"$OUT/exports.def" "$OUT/$NAME.obj" $LIBS /out:"$OUT/$DLL"
echo "OK: build/$DLL ($(wc -c < "$OUT/$DLL") bytes)"
