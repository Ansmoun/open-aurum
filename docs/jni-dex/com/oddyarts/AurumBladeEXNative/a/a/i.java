package com.oddyarts.AurumBladeEXNative.a.a;

/* loaded from: /workspace/github__Ansmoun__open-aurum/extracted/classes.dex */
class i implements java.lang.Runnable {
    final /* synthetic */ com.oddyarts.AurumBladeEXNative.a.a.h a;
    private final /* synthetic */ com.oddyarts.AurumBladeEXNative.a.a.k b;
    private final /* synthetic */ java.util.List c;
    private final /* synthetic */ java.util.List d;

    i(com.oddyarts.AurumBladeEXNative.a.a.h hVar, com.oddyarts.AurumBladeEXNative.a.a.k kVar, java.util.List list, java.util.List list2) {
        this.a = hVar;
        this.b = kVar;
        this.c = list;
        this.d = list2;
    }

    @Override // java.lang.Runnable
    public void run() {
        this.b.a((com.oddyarts.AurumBladeEXNative.a.a.r) this.c.get(0), (com.oddyarts.AurumBladeEXNative.a.a.p) this.d.get(0));
    }
}
