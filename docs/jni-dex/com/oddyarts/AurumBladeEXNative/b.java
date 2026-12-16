package com.oddyarts.AurumBladeEXNative;

/* loaded from: /workspace/github__Ansmoun__open-aurum/extracted/classes.dex */
class b implements android.view.View.OnClickListener {
    private final /* synthetic */ android.content.SharedPreferences.Editor a;
    private final /* synthetic */ android.content.Context b;
    private final /* synthetic */ android.app.Dialog c;

    b(android.content.SharedPreferences.Editor editor, android.content.Context context, android.app.Dialog dialog) {
        this.a = editor;
        this.b = context;
        this.c = dialog;
    }

    @Override // android.view.View.OnClickListener
    public void onClick(android.view.View view) {
        if (this.a != null) {
            this.a.putBoolean("dontshowagain", true);
            this.a.commit();
        }
        this.b.startActivity(new android.content.Intent("android.intent.action.VIEW", android.net.Uri.parse("market://details?id=com.oddyarts.StoneOfLifeNative")));
        this.c.dismiss();
    }
}
