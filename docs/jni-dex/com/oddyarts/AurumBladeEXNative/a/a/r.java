package com.oddyarts.AurumBladeEXNative.a.a;

/* loaded from: /workspace/github__Ansmoun__open-aurum/extracted/classes.dex */
public class r {
    java.lang.String a;
    java.lang.String b;
    java.lang.String c;
    java.lang.String d;
    long e;
    int f;
    java.lang.String g;
    java.lang.String h;
    java.lang.String i;
    java.lang.String j;

    public r(java.lang.String str, java.lang.String str2, java.lang.String str3) {
        this.a = str;
        this.i = str2;
        org.json.JSONObject jSONObject = new org.json.JSONObject(this.i);
        this.b = jSONObject.optString("orderId");
        this.c = jSONObject.optString("packageName");
        this.d = jSONObject.optString("productId");
        this.e = jSONObject.optLong("purchaseTime");
        this.f = jSONObject.optInt("purchaseState");
        this.g = jSONObject.optString("developerPayload");
        this.h = jSONObject.optString("token", jSONObject.optString("purchaseToken"));
        this.j = str3;
    }

    public java.lang.String a() {
        return this.a;
    }

    public java.lang.String b() {
        return this.b;
    }

    public java.lang.String c() {
        return this.c;
    }

    public java.lang.String d() {
        return this.d;
    }

    public long e() {
        return this.e;
    }

    public int f() {
        return this.f;
    }

    public java.lang.String g() {
        return this.g;
    }

    public java.lang.String h() {
        return this.h;
    }

    public java.lang.String i() {
        return this.i;
    }

    public java.lang.String j() {
        return this.j;
    }

    public java.lang.String toString() {
        return "PurchaseInfo(type:" + this.a + "):" + this.i;
    }
}
