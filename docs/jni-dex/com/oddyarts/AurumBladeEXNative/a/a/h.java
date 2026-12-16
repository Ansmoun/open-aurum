package com.oddyarts.AurumBladeEXNative.a.a;

/* loaded from: /workspace/github__Ansmoun__open-aurum/extracted/classes.dex */
class h implements java.lang.Runnable {
    final /* synthetic */ com.oddyarts.AurumBladeEXNative.a.a.d a;
    private final /* synthetic */ java.util.List b;
    private final /* synthetic */ com.oddyarts.AurumBladeEXNative.a.a.k c;
    private final /* synthetic */ android.os.Handler d;
    private final /* synthetic */ com.oddyarts.AurumBladeEXNative.a.a.l e;

    h(com.oddyarts.AurumBladeEXNative.a.a.d dVar, java.util.List list, com.oddyarts.AurumBladeEXNative.a.a.k kVar, android.os.Handler handler, com.oddyarts.AurumBladeEXNative.a.a.l lVar) {
        this.a = dVar;
        this.b = list;
        this.c = kVar;
        this.d = handler;
        this.e = lVar;
    }

    @Override // java.lang.Runnable
    public void run() {
        java.util.ArrayList arrayList = new java.util.ArrayList();
        for (com.oddyarts.AurumBladeEXNative.a.a.r rVar : this.b) {
            try {
                this.a.a(rVar);
                arrayList.add(new com.oddyarts.AurumBladeEXNative.a.a.p(0, "Successful consume of sku " + rVar.d()));
            } catch (com.oddyarts.AurumBladeEXNative.a.a.c e) {
                arrayList.add(e.a());
            }
        }
        this.a.c();
        if (!this.a.d && this.c != null) {
            this.d.post(new com.oddyarts.AurumBladeEXNative.a.a.i(this, this.c, this.b, arrayList));
        }
        if (this.a.d || this.e == null) {
            return;
        }
        this.d.post(new com.oddyarts.AurumBladeEXNative.a.a.j(this, this.e, this.b, arrayList));
    }
}
