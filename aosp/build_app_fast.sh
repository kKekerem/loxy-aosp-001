#!/bin/bash
set -e
export JAVA_HOME=/home/developer/aosp/prebuilts/jdk/jdk21/linux-x86
export PATH=/home/developer/aosp/prebuilts/jdk/jdk21/linux-x86/bin:/home/developer/aosp/out/host/linux-x86/bin:$PATH
cd /home/developer/aosp

APP=$1
if [ "$APP" = "Dialer" ]; then
    prebuilts/build-tools/linux-x86/bin/ninja -f out/fast_dialer.ninja -j12 out/soong/.intermediates/packages/apps/Dialer/Dialer/android_common/Dialer.apk
elif [ "$APP" = "messaging" ]; then
    prebuilts/build-tools/linux-x86/bin/ninja -f out/fast_messaging.ninja -j12 out/soong/.intermediates/packages/apps/Messaging/messaging/android_common/messaging.apk
elif [ "$APP" = "Settings" ]; then
    prebuilts/build-tools/linux-x86/bin/ninja -f out/fast_settings.ninja -j12 out/soong/.intermediates/packages/apps/Settings/Settings/android_common/Settings.apk
fi
