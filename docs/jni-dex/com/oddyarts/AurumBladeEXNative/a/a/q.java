package com.oddyarts.AurumBladeEXNative.a.a;

/* loaded from: /workspace/github__Ansmoun__open-aurum/extracted/classes.dex */
public class q {
    java.util.Map<java.lang.String, com.oddyarts.AurumBladeEXNative.a.a.t> a = new java.util.HashMap();
    java.util.Map<java.lang.String, com.oddyarts.AurumBladeEXNative.a.a.r> b = new java.util.HashMap();

    q() {
    }

    public com.oddyarts.AurumBladeEXNative.a.a.t a(java.lang.String str) {
        return this.a.get(str);
    }

    java.util.List<java.lang.String> a() {
        return new java.util.ArrayList(this.b.keySet());
    }

    void a(com.oddyarts.AurumBladeEXNative.a.a.r rVar) {
        this.b.put(rVar.d(), rVar);
    }

    void a(com.oddyarts.AurumBladeEXNative.a.a.t tVar) {
        this.a.put(tVar.a(), tVar);
    }

    public com.oddyarts.AurumBladeEXNative.a.a.r b(java.lang.String str) {
        return this.b.get(str);
    }

    java.util.List<com.oddyarts.AurumBladeEXNative.a.a.r> b() {
        return new java.util.ArrayList(this.b.values());
    }

    public boolean c(java.lang.String str) {
        return this.b.containsKey(str);
    }

    public boolean d(java.lang.String str) {
        return this.a.containsKey(str);
    }

    public void e(java.lang.String str) {
        if (this.b.containsKey(str)) {
            this.b.remove(str);
        }
    }

    java.util.List<java.lang.String> f(java.lang.String str) {
        java.util.ArrayList arrayList = new java.util.ArrayList();
        for (com.oddyarts.AurumBladeEXNative.a.a.r rVar : this.b.values()) {
            if (rVar.a().equals(str)) {
                arrayList.add(rVar.d());
            }
        }
        return arrayList;
    }
}
