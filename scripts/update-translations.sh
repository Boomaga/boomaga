#!/bin/sh

set -eu

repo_root=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
translations_dir="$repo_root/src/boomaga/translations"
metainfo_file="$repo_root/src/boomaga/misc/io.github.boomaga.boomaga.metainfo.xml.in"
metainfo_pot="$translations_dir/metainfo/boomaga-metainfo.pot"

if [ "$#" -gt 0 ]; then
    lupdate_bin=$1
elif [ -n "${LUPDATE:-}" ]; then
    lupdate_bin=$LUPDATE
elif command -v lupdate-qt6 >/dev/null 2>&1; then
    lupdate_bin=$(command -v lupdate-qt6)
elif [ -x /usr/lib/qt6/bin/lupdate ]; then
    lupdate_bin=/usr/lib/qt6/bin/lupdate
elif command -v lupdate >/dev/null 2>&1 && lupdate -version 2>&1 | grep -q 'version 6\.'; then
    lupdate_bin=$(command -v lupdate)
else
    echo "Qt 6 lupdate was not found. Set LUPDATE or pass its path as the first argument." >&2
    exit 1
fi

if ! command -v xgettext >/dev/null 2>&1; then
    echo "xgettext was not found. Install gettext." >&2
    exit 1
fi

set -- "$translations_dir/src.boomaga.ts"
for ts_file in "$translations_dir"/boomaga_*.ts; do
    # Qt 6 does not recognize this legacy POSIX language tag. Weblate fills in
    # missing Uzbek units after importing the synchronized source strings.
    if [ "$(basename -- "$ts_file")" = "boomaga_uz@Latn.ts" ]; then
        continue
    fi
    set -- "$@" "$ts_file"
done

"$lupdate_bin" \
    -no-obsolete \
    -locations none \
    "$repo_root/src/boomaga" \
    -ts "$@"

# Only the template is updated here. Weblate merges it into the PO files.
new_pot=$(mktemp)
trap 'rm -f "$new_pot"' EXIT
xgettext \
    --from-code=UTF-8 \
    --no-location \
    --package-name=Boomaga \
    --copyright-holder="Boomaga team" \
    --msgid-bugs-address=https://github.com/Boomaga/boomaga/issues \
    --output="$new_pot" \
    "$metainfo_file"

# Keep the old file if nothing but the creation date has changed.
strip_date() {
    sed '/^"POT-Creation-Date:/d' "$1"
}
if [ ! -f "$metainfo_pot" ] || [ "$(strip_date "$new_pot")" != "$(strip_date "$metainfo_pot")" ]; then
    mkdir -p "$(dirname -- "$metainfo_pot")"
    cat "$new_pot" > "$metainfo_pot"
fi
