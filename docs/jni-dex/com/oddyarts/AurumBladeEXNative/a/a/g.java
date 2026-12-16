package com.oddyarts.AurumBladeEXNative.a.a;

/* loaded from: /workspace/github__Ansmoun__open-aurum/extracted/classes.dex */
class g implements java.lang.Runnable {
    final /* synthetic */ com.oddyarts.AurumBladeEXNative.a.a.f a;
    private final /* synthetic */ com.oddyarts.AurumBladeEXNative.a.a.o b;
    private final /* synthetic */ com.oddyarts.AurumBladeEXNative.a.a.p c;
    private final /* synthetic */ com.oddyarts.AurumBladeEXNative.a.a.q d;

    g(com.oddyarts.AurumBladeEXNative.a.a.f fVar, com.oddyarts.AurumBladeEXNative.a.a.o oVar, com.oddyarts.AurumBladeEXNative.a.a.p pVar, com.oddyarts.AurumBladeEXNative.a.a.q qVar) {
        this.a = fVar;
        this.b = oVar;
        this.c = pVar;
        this.d = qVar;
    }

    @Override // java.lang.Runnable
    public void run() {
        this.b.a(this.c, this.d);
    }
}
