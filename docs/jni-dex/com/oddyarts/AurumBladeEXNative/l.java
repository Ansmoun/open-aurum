package com.oddyarts.AurumBladeEXNative;

/* loaded from: /workspace/github__Ansmoun__open-aurum/extracted/classes.dex */
class l implements android.content.DialogInterface.OnClickListener {
    final /* synthetic */ com.oddyarts.AurumBladeEXNative.AurumBladeEXNativeActivity a;

    l(com.oddyarts.AurumBladeEXNative.AurumBladeEXNativeActivity aurumBladeEXNativeActivity) {
        this.a = aurumBladeEXNativeActivity;
    }

    @Override // android.content.DialogInterface.OnClickListener
    public void onClick(android.content.DialogInterface dialogInterface, int i) {
        com.oddyarts.AurumBladeEXNative.x xVar;
        xVar = this.a.j;
        xVar.a.a.exitGame();
    }
}
