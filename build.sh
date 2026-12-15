#!/bin/bash
set -eu
BT=$(realpath "${BT:-../sdk/android-15}")
AJ=$(realpath "${AJ:-../sdk/android-35/android.jar}")
KS=$(realpath "${KS:-../sign.p12}")
if [ "${1:-}" != --package ];then bash native.sh;fi
mkdir -p build/classes
"$BT/aapt2" compile --dir res -o build/res.zip
"$BT/aapt2" link -I "$AJ" -A assets --manifest AndroidManifest.xml -o build/base.apk build/res.zip
java -m jdk.compiler/com.sun.tools.javac.Main -source 8 -target 8 -bootclasspath "$AJ:$BT/core-lambda-stubs.jar" -d build/classes Main.java
cd build
"$BT/d8" --min-api 26 --lib "$AJ" --output . classes/br/marealta/game/*.class
zip -q base.apk classes.dex lib/*/*.so
"$BT/zipalign" -f -P 16 4 base.apk aligned.apk
"$BT/apksigner" sign --ks "$KS" --ks-pass env:KSPASS --out signed.apk aligned.apk
"$BT/apksigner" verify --verbose signed.apk
"$BT/aapt" dump badging signed.apk | head -20
cp signed.apk ../MareAlta-Android.apk
