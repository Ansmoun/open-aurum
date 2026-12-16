package com.oddyarts.AurumBladeEXNative;

/* loaded from: /workspace/github__Ansmoun__open-aurum/extracted/classes.dex */
public class v {
    private static long a = 0;

    public static void a() {
        a = java.lang.System.currentTimeMillis();
    }

    public static long b() {
        a = java.lang.System.currentTimeMillis() - a;
        return a;
    }
}
