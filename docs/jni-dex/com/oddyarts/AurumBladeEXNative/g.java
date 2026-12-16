package com.oddyarts.AurumBladeEXNative;

/* loaded from: /workspace/github__Ansmoun__open-aurum/extracted/classes.dex */
class g implements com.oddyarts.AurumBladeEXNative.a.a.k {
    final /* synthetic */ com.oddyarts.AurumBladeEXNative.AurumBladeEXNativeActivity a;

    g(com.oddyarts.AurumBladeEXNative.AurumBladeEXNativeActivity aurumBladeEXNativeActivity) {
        this.a = aurumBladeEXNativeActivity;
    }

    @Override // com.oddyarts.AurumBladeEXNative.a.a.k
    public void a(com.oddyarts.AurumBladeEXNative.a.a.r rVar, com.oddyarts.AurumBladeEXNative.a.a.p pVar) {
        com.oddyarts.AurumBladeEXNative.a.a.d dVar;
        com.oddyarts.AurumBladeEXNative.x xVar;
        android.util.Log.d("AurumBlade", "Consumption finished");
        dVar = this.a.p;
        if (dVar == null) {
            return;
        }
        if (pVar.c()) {
            android.util.Log.d("AurumBlade", "Consumption successful. Provisioning.");
            xVar = this.a.j;
            xVar.a.a.ndkResultPurchaseStr(rVar.d().getBytes());
        } else {
            this.a.b("Error while consuming");
        }
        android.util.Log.d("AurumBlade", "End consumption flow.");
    }
}
