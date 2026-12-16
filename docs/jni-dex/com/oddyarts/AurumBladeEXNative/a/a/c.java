package com.oddyarts.AurumBladeEXNative.a.a;

/* loaded from: /workspace/github__Ansmoun__open-aurum/extracted/classes.dex */
public class c extends java.lang.Exception {
    com.oddyarts.AurumBladeEXNative.a.a.p a;

    public c(int i, java.lang.String str) {
        this(new com.oddyarts.AurumBladeEXNative.a.a.p(i, str));
    }

    public c(int i, java.lang.String str, java.lang.Exception exc) {
        this(new com.oddyarts.AurumBladeEXNative.a.a.p(i, str), exc);
    }

    public c(com.oddyarts.AurumBladeEXNative.a.a.p pVar) {
        this(pVar, (java.lang.Exception) null);
    }

    public c(com.oddyarts.AurumBladeEXNative.a.a.p pVar, java.lang.Exception exc) {
        super(pVar.b(), exc);
        this.a = pVar;
    }

    public com.oddyarts.AurumBladeEXNative.a.a.p a() {
        return this.a;
    }
}
