package com.oddyarts.AurumBladeEXNative;

/* loaded from: /workspace/github__Ansmoun__open-aurum/extracted/classes.dex */
class d implements android.view.View.OnClickListener {
    private final /* synthetic */ android.content.SharedPreferences.Editor a;
    private final /* synthetic */ android.app.Dialog b;

    d(android.content.SharedPreferences.Editor editor, android.app.Dialog dialog) {
        this.a = editor;
        this.b = dialog;
    }

    @Override // android.view.View.OnClickListener
    public void onClick(android.view.View view) {
        if (this.a != null) {
            this.a.putBoolean("dontshowagain", true);
            this.a.commit();
        }
        this.b.dismiss();
    }
}
