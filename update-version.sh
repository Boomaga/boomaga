#!/usr/bin/env bash

set -euo pipefail

usage() {
    printf 'Usage: %s VERSION MESSAGE\n' "$(basename "$0")" >&2
    printf 'Example: %s 3.1.0 "Initial Debian packaging"\n' "$(basename "$0")" >&2
    exit 2
}

[[ $# -eq 2 ]] || usage

version=$1
message=$2
[[ -n $message ]] || usage
if [[ $version =~ ^([0-9]+)(\.([0-9]+))?(\.([0-9]+))?(-([[:alnum:].-]+))?$ ]]; then
    major=${BASH_REMATCH[1]}
    minor=${BASH_REMATCH[3]:-0}
    patch=${BASH_REMATCH[5]:-0}
    beta=${BASH_REMATCH[7]:-}
else
    printf 'Invalid version: %s\n' "$version" >&2
    usage
fi

repo_root=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
cmake_file="$repo_root/CMakeLists.txt"
changelog_file="$repo_root/debian/changelog"
metainfo_file="$repo_root/src/boomaga/misc/io.github.boomaga.boomaga.metainfo.xml.in"

for file in "$cmake_file" "$changelog_file" "$metainfo_file"; do
    [[ -f $file ]] || {
        printf 'Unable to find %s\n' "$file" >&2
        exit 1
    }
done

# AppStream sorts "4.1.0~beta1" before "4.1.0", but "4.1.0-beta1" after it.
release_version="$major.$minor.$patch${beta:+~$beta}"
release_tag="v$major.$minor.$patch${beta:+-$beta}"
release_type=${beta:+development}

grep -q '^  <releases>$' "$metainfo_file" || {
    printf 'Unable to find the <releases> section in %s\n' "$metainfo_file" >&2
    exit 1
}
if grep -qF "<release version=\"$release_version\"" "$metainfo_file"; then
    printf 'Release %s already exists in %s\n' "$release_version" "$metainfo_file" >&2
    exit 1
fi

if [[ -n $beta ]]; then
    beta_line="set(BETA_VERSION $beta)"
else
    beta_line="#set(BETA_VERSION beta5)"
fi

VERSION_MAJOR=$major VERSION_MINOR=$minor VERSION_PATCH=$patch \
VERSION_BETA_LINE="$beta_line" \
perl -0pi -e '
    s/^set\(MAJOR_VERSION\s+\d+\)$/set(MAJOR_VERSION $ENV{VERSION_MAJOR})/m;
    s/^set\(MINOR_VERSION\s+\d+\)$/set(MINOR_VERSION $ENV{VERSION_MINOR})/m;
    s/^set\(PATCH_VERSION\s+\d+\)$/set(PATCH_VERSION $ENV{VERSION_PATCH})/m;
    s/^#?set\(BETA_VERSION\s+[^)]+\)$/$ENV{VERSION_BETA_LINE}/m;
' "$cmake_file"

distribution=$(sed -n '1s/^boomaga ([^)]*) \([^;]*\);.*/\1/p' "$changelog_file")
maintainer=$(sed -n 's/^ -- //p' "$changelog_file" | head -n 1 | sed 's/  [A-Z][a-z][a-z], .*//')
[[ -n $distribution && -n $maintainer ]] || {
    printf 'Unable to determine Debian changelog metadata from %s\n' "$changelog_file" >&2
    exit 1
}

temporary_changelog=$(mktemp "${changelog_file}.XXXXXX")
trap 'rm -f "$temporary_changelog"' EXIT
{
    printf 'boomaga (%s-1) %s; urgency=medium\n\n' "$version" "$distribution"
    printf '  * %s\n\n' "$message"
    printf ' -- %s  %s\n\n' "$maintainer" "$(date -R)"
    cat "$changelog_file"
} > "$temporary_changelog"
mv "$temporary_changelog" "$changelog_file"

# "@" is escaped too, because CMake expands @VAR@ in the metainfo template.
RELEASE_VERSION=$release_version RELEASE_TAG=$release_tag RELEASE_TYPE=$release_type \
RELEASE_DATE=$(date +%F) RELEASE_MESSAGE=$message \
perl -0pi -e '
    my $message = $ENV{RELEASE_MESSAGE};
    $message =~ s/&/&amp;/g;
    $message =~ s/</&lt;/g;
    $message =~ s/>/&gt;/g;
    $message =~ s/\@/&#64;/g;
    my $type = $ENV{RELEASE_TYPE} ? qq( type="$ENV{RELEASE_TYPE}") : "";
    my $release = <<"END";
    <release version="$ENV{RELEASE_VERSION}"$type date="$ENV{RELEASE_DATE}">
      <url type="details">https://github.com/Boomaga/boomaga/releases/tag/$ENV{RELEASE_TAG}</url>
      <description translate="no">
        <ul>
          <li>$message</li>
        </ul>
      </description>
    </release>
END
    s/^  <releases>\n/  <releases>\n$release/m;
' "$metainfo_file"

printf 'Updated Boomaga version to %s%s in %s\n' "$major.$minor.$patch" "${beta:+-$beta}" "$cmake_file"
printf 'Added Debian changelog entry for %s in %s\n' "$version" "$changelog_file"
printf 'Added AppStream release entry for %s in %s\n' "$release_version" "$metainfo_file"
