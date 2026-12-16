package com.oddyarts.AurumBladeEXNative;

/* loaded from: /workspace/github__Ansmoun__open-aurum/extracted/classes.dex */
class e implements com.oddyarts.AurumBladeEXNative.a.a.o {
    final /* synthetic */ com.oddyarts.AurumBladeEXNative.AurumBladeEXNativeActivity a;

    e(com.oddyarts.AurumBladeEXNative.AurumBladeEXNativeActivity aurumBladeEXNativeActivity) {
        this.a = aurumBladeEXNativeActivity;
    }

    @Override // com.oddyarts.AurumBladeEXNative.a.a.o
    public void a(com.oddyarts.AurumBladeEXNative.a.a.p pVar, com.oddyarts.AurumBladeEXNative.a.a.q qVar) {
        com.oddyarts.AurumBladeEXNative.a.a.d dVar;
        com.oddyarts.AurumBladeEXNative.a.a.d dVar2;
        android.util.Log.d("IN_APP_V3", "Query inventory finished.");
        dVar = this.a.p;
        if (dVar == null) {
            return;
        }
        if (pVar.d()) {
            this.a.b("Failed to query inventory: " + pVar);
            return;
        }
        android.util.Log.d("IN_APP_V3", "Query inventory was successful.");
        java.util.ArrayList arrayList = new java.util.ArrayList();
        arrayList.add("com.oddyarts.aurumblade.gem_1");
        arrayList.add("com.oddyarts.aurumblade.gem_10");
        arrayList.add("com.oddyarts.aurumblade.gem_2");
        arrayList.add("com.oddyarts.aurumblade.gem_20");
        arrayList.add("com.oddyarts.aurumblade.gem_3");
        arrayList.add("com.oddyarts.aurumblade.gem_5");
        int i = 0;
        while (true) {
            int i2 = i;
            if (i2 >= arrayList.size()) {
                android.util.Log.d("IN_APP_V3", "Initial inventory query finished; enabling main UI.");
                return;
            }
            java.lang.String str = (java.lang.String) arrayList.get(i2);
            com.oddyarts.AurumBladeEXNative.a.a.r b = qVar.b(str);
            if (b != null && this.a.a(b)) {
                android.util.Log.d("AurumBlade", "We have gas. Consuming it.");
                dVar2 = this.a.p;
                dVar2.a(qVar.b(str), this.a.f);
            }
            i = i2 + 1;
        }
    }
}
