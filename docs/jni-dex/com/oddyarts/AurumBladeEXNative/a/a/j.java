package com.oddyarts.AurumBladeEXNative.a.a;

/* loaded from: /workspace/github__Ansmoun__open-aurum/extracted/classes.dex */
class j implements java.lang.Runnable {
    final /* synthetic */ com.oddyarts.AurumBladeEXNative.a.a.h a;
    private final /* synthetic */ com.oddyarts.AurumBladeEXNative.a.a.l b;
    private final /* synthetic */ java.util.List c;
    private final /* synthetic */ java.util.List d;

    j(com.oddyarts.AurumBladeEXNative.a.a.h hVar, com.oddyarts.AurumBladeEXNative.a.a.l lVar, java.util.List list, java.util.List list2) {
        this.a = hVar;
        this.b = lVar;
        this.c = list;
        this.d = list2;
    }

    @Override // java.lang.Runnable
    public void run() {
        this.b.a(this.c, this.d);
    }
}
