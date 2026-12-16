package com.oddyarts.AurumBladeEXNative;

/* loaded from: /workspace/github__Ansmoun__open-aurum/extracted/classes.dex */
class h implements com.oddyarts.AurumBladeEXNative.a.a.n {
    final /* synthetic */ com.oddyarts.AurumBladeEXNative.AurumBladeEXNativeActivity a;

    h(com.oddyarts.AurumBladeEXNative.AurumBladeEXNativeActivity aurumBladeEXNativeActivity) {
        this.a = aurumBladeEXNativeActivity;
    }

    @Override // com.oddyarts.AurumBladeEXNative.a.a.n
    public void a(com.oddyarts.AurumBladeEXNative.a.a.p pVar) {
        com.oddyarts.AurumBladeEXNative.a.a.d dVar;
        com.oddyarts.AurumBladeEXNative.a.a.d dVar2;
        this.a.q = false;
        if (!pVar.c()) {
            android.util.Log.d("IN_APP_V3", "Problem setting up In-app Billing: " + pVar);
            return;
        }
        dVar = this.a.p;
        if (dVar != null) {
            android.util.Log.d("IN_APP_V3", "Setup successful. Querying inventory.");
            dVar2 = this.a.p;
            dVar2.a(this.a.d);
            this.a.q = true;
        }
    }
}
