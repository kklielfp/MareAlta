#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
repo=kklielfp/MareAlta
tags=(pc-v0.1.0 pc-v0.2.0 pc-v0.3.0 pc-v0.3.1 android-v0.3.2-mobile.1 android-v0.3.2-mobile.2 pc-v0.3.2 pc-v0.4.0 pc-v0.4.1 pc-v0.4.2 pc-v0.4.3 pc-v0.4.3-torcidas)
for tag in "${tags[@]}"; do
 (cd "$tag" && sha256sum -c SHA256SUMS)
done
for tag in "${tags[@]}"; do
 asset=$(awk '{print $2}' "$tag/SHA256SUMS")
 if gh release view "$tag" --repo "$repo" --json assets --jq '.assets[].name' > "$RUNNER_TEMP/$tag.list"; then
   for file in "$asset" SHA256SUMS; do
     if ! grep -Fxq "$file" "$RUNNER_TEMP/$tag.list"; then
       gh release upload "$tag" "$tag/$file" --repo "$repo"
     fi
   done
 else
   gh release create "$tag" --repo "$repo" --verify-tag --title "Maré Alta · $tag" --notes-file "$tag/notas.md" "$tag/$asset" "$tag/SHA256SUMS"
 fi
done
