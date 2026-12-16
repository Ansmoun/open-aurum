package com.oddyarts.AurumBladeEXNative;

/* loaded from: /workspace/github__Ansmoun__open-aurum/extracted/classes.dex */
public class a {
    private static final java.lang.String a = "S.O.L : STONE OF LIFE";
    private static final java.lang.String b = "com.oddyarts.StoneOfLifeNative";
    private static final int c = 3;
    private static final int d = 7;

    public static void a(android.content.Context context, android.content.SharedPreferences.Editor editor, java.lang.String str, java.lang.String str2, java.lang.String str3, java.lang.String str4) {
        android.app.Dialog dialog = new android.app.Dialog(context);
        dialog.setTitle(a);
        android.widget.LinearLayout linearLayout = new android.widget.LinearLayout(context);
        linearLayout.setOrientation(1);
        android.widget.TextView textView = new android.widget.TextView(context);
        textView.setText(str);
        textView.setWidth(240);
        textView.setPadding(4, 0, 4, 10);
        linearLayout.addView(textView);
        android.widget.Button button = new android.widget.Button(context);
        button.setText(str2);
        button.setOnClickListener(new com.oddyarts.AurumBladeEXNative.b(editor, context, dialog));
        linearLayout.addView(button);
        android.widget.Button button2 = new android.widget.Button(context);
        button2.setText(str3);
        button2.setOnClickListener(new com.oddyarts.AurumBladeEXNative.c(dialog));
        linearLayout.addView(button2);
        android.widget.Button button3 = new android.widget.Button(context);
        button3.setText(str4);
        button3.setOnClickListener(new com.oddyarts.AurumBladeEXNative.d(editor, dialog));
        linearLayout.addView(button3);
        dialog.setContentView(linearLayout);
        dialog.show();
    }

    public static void a(android.content.Context context, java.lang.String str, java.lang.String str2, java.lang.String str3, java.lang.String str4) {
        android.content.SharedPreferences sharedPreferences = context.getSharedPreferences(b, 0);
        if (sharedPreferences == null || sharedPreferences.getBoolean("dontshowagain", false)) {
            return;
        }
        android.content.SharedPreferences.Editor edit = sharedPreferences.edit();
        long j = sharedPreferences.getLong("launch_count", 0L) + 1;
        edit.putLong("launch_count", j);
        java.lang.Long valueOf = java.lang.Long.valueOf(sharedPreferences.getLong("date_firstlaunch", 0L));
        if (valueOf.longValue() == 0) {
            valueOf = java.lang.Long.valueOf(java.lang.System.currentTimeMillis());
            edit.putLong("date_firstlaunch", valueOf.longValue());
        }
        if (j >= 7 && java.lang.System.currentTimeMillis() >= valueOf.longValue() + 259200000) {
            a(context, edit, str, str2, str3, str4);
        }
        edit.commit();
    }
}
