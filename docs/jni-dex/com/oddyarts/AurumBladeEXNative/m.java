package com.oddyarts.AurumBladeEXNative;

/* loaded from: /workspace/github__Ansmoun__open-aurum/extracted/classes.dex */
class m extends android.os.Handler {
    com.oddyarts.AurumBladeEXNative.AurumBladeEXNativeActivity a;

    public m(com.oddyarts.AurumBladeEXNative.AurumBladeEXNativeActivity aurumBladeEXNativeActivity) {
        this.a = aurumBladeEXNativeActivity;
    }

    @Override // android.os.Handler
    public void handleMessage(android.os.Message message) {
        com.oddyarts.AurumBladeEXNative.s sVar;
        com.oddyarts.AurumBladeEXNative.s sVar2;
        switch (message.what) {
            case 0:
                this.a.f();
                break;
            case 1:
                sVar2 = com.oddyarts.AurumBladeEXNative.AurumBladeEXNativeActivity.k;
                sVar2.f();
                break;
            case 2:
                sVar = com.oddyarts.AurumBladeEXNative.AurumBladeEXNativeActivity.k;
                sVar.g();
                break;
        }
    }
}
