package com.oddyarts.AurumBladeEXNative;

/* loaded from: /workspace/github__Ansmoun__open-aurum/extracted/classes.dex */
class f implements com.oddyarts.AurumBladeEXNative.a.a.m {
    final /* synthetic */ com.oddyarts.AurumBladeEXNative.AurumBladeEXNativeActivity a;

    f(com.oddyarts.AurumBladeEXNative.AurumBladeEXNativeActivity aurumBladeEXNativeActivity) {
        this.a = aurumBladeEXNativeActivity;
    }

    @Override // com.oddyarts.AurumBladeEXNative.a.a.m
    public void a(com.oddyarts.AurumBladeEXNative.a.a.p pVar, com.oddyarts.AurumBladeEXNative.a.a.r rVar) {
        com.oddyarts.AurumBladeEXNative.a.a.d dVar;
        com.oddyarts.AurumBladeEXNative.a.a.d dVar2;
        android.util.Log.d("AurumBlade", "Purchase finished");
        dVar = this.a.p;
        if (dVar == null) {
            return;
        }
        if (pVar.d()) {
            if (pVar.a() == -1002) {
                this.a.b("Error purchasing. Please try it again");
            }
        } else {
            if (!this.a.a(rVar)) {
                this.a.b("Error purchasing. Authenticity verification failed.");
                return;
            }
            android.util.Log.d("AurumBlade", "Purchase successful.");
            java.lang.String d = rVar.d();
            if (d == null || d.length() <= "com.oddyarts.aurumblade.gem".length()) {
                return;
            }
            android.util.Log.d("AurumBlade", "Purchase is gas. Starting gas consumption.");
            dVar2 = this.a.p;
            dVar2.a(rVar, this.a.f);
        }
    }
}
