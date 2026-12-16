package com.oddyarts.AurumBladeEXNative.a.a;

/* loaded from: /workspace/github__Ansmoun__open-aurum/extracted/classes.dex */
public class t {
    java.lang.String a;
    java.lang.String b;
    java.lang.String c;
    java.lang.String d;
    java.lang.String e;
    java.lang.String f;
    java.lang.String g;

    public t(java.lang.String str) {
        this(com.oddyarts.AurumBladeEXNative.a.a.d.P, str);
    }

    public t(java.lang.String str, java.lang.String str2) {
        this.a = str;
        this.g = str2;
        org.json.JSONObject jSONObject = new org.json.JSONObject(this.g);
        this.b = jSONObject.optString("productId");
        this.c = jSONObject.optString("type");
        this.d = jSONObject.optString("price");
        this.e = jSONObject.optString("title");
        this.f = jSONObject.optString("description");
    }

    public java.lang.String a() {
        return this.b;
    }

    public java.lang.String b() {
        return this.c;
    }

    public java.lang.String c() {
        return this.d;
    }

    public java.lang.String d() {
        return this.e;
    }

    public java.lang.String e() {
        return this.f;
    }

    public java.lang.String toString() {
        return "SkuDetails:" + this.g;
    }
}
