package com.oddyarts.AurumBladeEXNative.a.a;

/* loaded from: /workspace/github__Ansmoun__open-aurum/extracted/classes.dex */
class f implements java.lang.Runnable {
    final /* synthetic */ com.oddyarts.AurumBladeEXNative.a.a.d a;
    private final /* synthetic */ boolean b;
    private final /* synthetic */ java.util.List c;
    private final /* synthetic */ com.oddyarts.AurumBladeEXNative.a.a.o d;
    private final /* synthetic */ android.os.Handler e;

    f(com.oddyarts.AurumBladeEXNative.a.a.d dVar, boolean z, java.util.List list, com.oddyarts.AurumBladeEXNative.a.a.o oVar, android.os.Handler handler) {
        this.a = dVar;
        this.b = z;
        this.c = list;
        this.d = oVar;
        this.e = handler;
    }

    @Override // java.lang.Runnable
    public void run() {
        com.oddyarts.AurumBladeEXNative.a.a.p pVar = new com.oddyarts.AurumBladeEXNative.a.a.p(0, "Inventory refresh successful.");
        com.oddyarts.AurumBladeEXNative.a.a.q qVar = null;
        try {
            qVar = this.a.a(this.b, this.c);
        } catch (com.oddyarts.AurumBladeEXNative.a.a.c e) {
            pVar = e.a();
        }
        this.a.c();
        if (this.a.d || this.d == null) {
            return;
        }
        this.e.post(new com.oddyarts.AurumBladeEXNative.a.a.g(this, this.d, pVar, qVar));
    }
}
