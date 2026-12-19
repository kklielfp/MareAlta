#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
repo=kklielfp/MareAlta
tags=(pc-v0.1.0 pc-v0.2.0 pc-v0.3.0 pc-v0.3.1 android-v0.3.2-mobile.1 android-v0.3.2-mobile.2 pc-v0.3.2 pc-v0.4.0 pc-v0.4.1 pc-v0.4.2 pc-v0.4.3 pc-v0.4.3-torcidas pc-v0.5.0 pc-v0.6.0 pc-v0.6.1)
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
   case "$tag" in
     pc-v0.4.0) target=(--target 6c8a3ea58f9191a18d148ca5578e7fc9e58d7093 --latest=false);;
     pc-v0.4.1) target=(--target fe88a59987ea0ba854c2b723bd9f722a3a711c78 --latest=false);;
     pc-v0.4.2) target=(--target 56d535234477733460761b55a62795c484df5f87 --latest=false);;
     pc-v0.4.3) target=(--target 3c019816f76d8d46896d23f4c8ce59fa664c23c2 --latest=false);;
     pc-v0.4.3-torcidas) target=(--target 736f37a34efe1d14fc4852dfae62cc4200c63444 --latest=false);;
     pc-v0.5.0) target=(--target 0a15d6cfb73510cef07dbf66ac797cebab7b4bd8 --latest=false);;
     pc-v0.6.0) target=(--target 359cc7b29839cc8d98834d594a6c1428ad806757 --latest=false);;
     pc-v0.6.1) target=(--target 04b891d40e8f5ca1dd154ba2547000477cc05878 --latest);;
     *) target=(--verify-tag);;
   esac
   gh release create "$tag" --repo "$repo" "${target[@]}" --title "Maré Alta · $tag" --notes-file "$tag/notas.md" "$tag/$asset" "$tag/SHA256SUMS"
 fi
done
