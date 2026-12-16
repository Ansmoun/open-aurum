package com.oddyarts.AurumBladeEXNative;

/* loaded from: /workspace/github__Ansmoun__open-aurum/extracted/classes.dex */
class u extends android.webkit.WebViewClient {
    final /* synthetic */ com.oddyarts.AurumBladeEXNative.s a;

    private u(com.oddyarts.AurumBladeEXNative.s sVar) {
        this.a = sVar;
    }

    /* synthetic */ u(com.oddyarts.AurumBladeEXNative.s sVar, com.oddyarts.AurumBladeEXNative.u uVar) {
        this(sVar);
    }

    @Override // android.webkit.WebViewClient
    public void onPageFinished(android.webkit.WebView webView, java.lang.String str) {
    }

    @Override // android.webkit.WebViewClient
    public void onPageStarted(android.webkit.WebView webView, java.lang.String str, android.graphics.Bitmap bitmap) {
        super.onPageStarted(webView, str, bitmap);
    }

    @Override // android.webkit.WebViewClient
    public void onReceivedError(android.webkit.WebView webView, int i, java.lang.String str, java.lang.String str2) {
    }

    @Override // android.webkit.WebViewClient
    public boolean shouldOverrideUrlLoading(android.webkit.WebView webView, java.lang.String str) {
        int i;
        boolean z;
        com.oddyarts.AurumBladeEXNative.AurumBladeEXNativeActivity aurumBladeEXNativeActivity;
        i = this.a.g;
        switch (i) {
            case 0:
                if (!this.a.a) {
                    z = true;
                    break;
                } else {
                    this.a.a = false;
                    z = false;
                    break;
                }
            default:
                z = false;
                break;
        }
        if (z) {
            this.a.a(false);
            android.content.Intent intent = new android.content.Intent("android.intent.action.VIEW", android.net.Uri.parse(str));
            aurumBladeEXNativeActivity = this.a.c;
            aurumBladeEXNativeActivity.startActivity(intent);
        } else {
            android.webkit.CookieManager.getInstance().removeAllCookie();
            webView.loadUrl(str);
        }
        return true;
    }
}
