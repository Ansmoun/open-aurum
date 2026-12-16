package com.oddyarts.AurumBladeEXNative.a.a;

/* loaded from: /workspace/github__Ansmoun__open-aurum/extracted/classes.dex */
class e implements android.content.ServiceConnection {
    final /* synthetic */ com.oddyarts.AurumBladeEXNative.a.a.d a;
    private final /* synthetic */ com.oddyarts.AurumBladeEXNative.a.a.n b;

    e(com.oddyarts.AurumBladeEXNative.a.a.d dVar, com.oddyarts.AurumBladeEXNative.a.a.n nVar) {
        this.a = dVar;
        this.b = nVar;
    }

    @Override // android.content.ServiceConnection
    public void onServiceConnected(android.content.ComponentName componentName, android.os.IBinder iBinder) {
        if (this.a.d) {
            return;
        }
        this.a.c("Billing service connected.");
        this.a.i = com.a.a.a.b.a(iBinder);
        java.lang.String packageName = this.a.h.getPackageName();
        try {
            this.a.c("Checking for in-app billing 3 support.");
            int a = this.a.i.a(3, packageName, com.oddyarts.AurumBladeEXNative.a.a.d.P);
            if (a != 0) {
                if (this.b != null) {
                    this.b.a(new com.oddyarts.AurumBladeEXNative.a.a.p(a, "Error checking for billing v3 support."));
                }
                this.a.e = false;
                return;
            }
            this.a.c("In-app billing version 3 supported for " + packageName);
            int a2 = this.a.i.a(3, packageName, com.oddyarts.AurumBladeEXNative.a.a.d.Q);
            if (a2 == 0) {
                this.a.c("Subscriptions AVAILABLE.");
                this.a.e = true;
            } else {
                this.a.c("Subscriptions NOT AVAILABLE. Response: " + a2);
            }
            this.a.c = true;
            if (this.b != null) {
                this.b.a(new com.oddyarts.AurumBladeEXNative.a.a.p(0, "Setup successful."));
            }
        } catch (android.os.RemoteException e) {
            if (this.b != null) {
                this.b.a(new com.oddyarts.AurumBladeEXNative.a.a.p(com.oddyarts.AurumBladeEXNative.a.a.d.w, "RemoteException while setting up in-app billing."));
            }
            e.printStackTrace();
        }
    }

    @Override // android.content.ServiceConnection
    public void onServiceDisconnected(android.content.ComponentName componentName) {
        this.a.c("Billing service disconnected.");
        this.a.i = null;
    }
}
