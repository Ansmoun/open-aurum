package com.oddyarts.AurumBladeEXNative.a.a;

/* loaded from: /workspace/github__Ansmoun__open-aurum/extracted/classes.dex */
public class p {
    int a;
    java.lang.String b;

    public p(int i, java.lang.String str) {
        this.a = i;
        if (str == null || str.trim().length() == 0) {
            this.b = com.oddyarts.AurumBladeEXNative.a.a.d.a(i);
        } else {
            this.b = java.lang.String.valueOf(str) + " (response: " + com.oddyarts.AurumBladeEXNative.a.a.d.a(i) + ")";
        }
    }

    public int a() {
        return this.a;
    }

    public java.lang.String b() {
        return this.b;
    }

    public boolean c() {
        return this.a == 0;
    }

    public boolean d() {
        return !c();
    }

    public java.lang.String toString() {
        return "IabResult: " + b();
    }
}
