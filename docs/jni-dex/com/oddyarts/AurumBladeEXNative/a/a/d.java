package com.oddyarts.AurumBladeEXNative.a.a;

/* loaded from: /workspace/github__Ansmoun__open-aurum/extracted/classes.dex */
public class d {
    public static final int A = -1005;
    public static final int B = -1006;
    public static final int C = -1007;
    public static final int D = -1008;
    public static final int E = -1009;
    public static final int F = -1010;
    public static final java.lang.String G = "RESPONSE_CODE";
    public static final java.lang.String H = "DETAILS_LIST";
    public static final java.lang.String I = "BUY_INTENT";
    public static final java.lang.String J = "INAPP_PURCHASE_DATA";
    public static final java.lang.String K = "INAPP_DATA_SIGNATURE";
    public static final java.lang.String L = "INAPP_PURCHASE_ITEM_LIST";
    public static final java.lang.String M = "INAPP_PURCHASE_DATA_LIST";
    public static final java.lang.String N = "INAPP_DATA_SIGNATURE_LIST";
    public static final java.lang.String O = "INAPP_CONTINUATION_TOKEN";
    public static final java.lang.String P = "inapp";
    public static final java.lang.String Q = "subs";
    public static final java.lang.String R = "ITEM_ID_LIST";
    public static final java.lang.String S = "ITEM_TYPE_LIST";
    public static final int n = 0;
    public static final int o = 1;
    public static final int p = 3;
    public static final int q = 4;
    public static final int r = 5;
    public static final int s = 6;
    public static final int t = 7;
    public static final int u = 8;
    public static final int v = -1000;
    public static final int w = -1001;
    public static final int x = -1002;
    public static final int y = -1003;
    public static final int z = -1004;
    com.oddyarts.AurumBladeEXNative.a.a.m T;
    boolean a = false;
    java.lang.String b = "IabHelper";
    boolean c = false;
    boolean d = false;
    boolean e = false;
    public boolean f = false;
    java.lang.String g = "";
    android.content.Context h;
    com.a.a.a.a i;
    android.content.ServiceConnection j;
    int k;
    java.lang.String l;
    java.lang.String m;

    public d(android.content.Context context, java.lang.String str) {
        this.m = null;
        this.h = context.getApplicationContext();
        this.m = str;
        c("IAB helper created.");
    }

    public static java.lang.String a(int i) {
        java.lang.String[] split = "0:OK/1:User Canceled/2:Unknown/3:Billing Unavailable/4:Item unavailable/5:Developer Error/6:Error/7:Item Already Owned/8:Item not owned".split("/");
        java.lang.String[] split2 = "0:OK/-1001:Remote exception during initialization/-1002:Bad response received/-1003:Purchase signature verification failed/-1004:Send intent failed/-1005:User cancelled/-1006:Unknown purchase response/-1007:Missing token/-1008:Unknown error/-1009:Subscriptions not available/-1010:Invalid consumption attempt".split("/");
        if (i > -1000) {
            return (i < 0 || i >= split.length) ? java.lang.String.valueOf(java.lang.String.valueOf(i)) + ":Unknown" : split[i];
        }
        int i2 = (-1000) - i;
        return (i2 < 0 || i2 >= split2.length) ? java.lang.String.valueOf(java.lang.String.valueOf(i)) + ":Unknown IAB Helper Error" : split2[i2];
    }

    private void d() {
        if (this.d) {
            throw new java.lang.IllegalStateException("IabHelper was disposed of, so it cannot be used.");
        }
    }

    int a(android.content.Intent intent) {
        java.lang.Object obj = intent.getExtras().get(G);
        if (obj == null) {
            d("Intent with no response code, assuming OK (known issue)");
            return 0;
        }
        if (obj instanceof java.lang.Integer) {
            return ((java.lang.Integer) obj).intValue();
        }
        if (obj instanceof java.lang.Long) {
            return (int) ((java.lang.Long) obj).longValue();
        }
        d("Unexpected type for intent response code.");
        d(obj.getClass().getName());
        throw new java.lang.RuntimeException("Unexpected type for intent response code: " + obj.getClass().getName());
    }

    int a(android.os.Bundle bundle) {
        java.lang.Object obj = bundle.get(G);
        if (obj == null) {
            c("Bundle with null response code, assuming OK (known issue)");
            return 0;
        }
        if (obj instanceof java.lang.Integer) {
            return ((java.lang.Integer) obj).intValue();
        }
        if (obj instanceof java.lang.Long) {
            return (int) ((java.lang.Long) obj).longValue();
        }
        d("Unexpected type for bundle response code.");
        d(obj.getClass().getName());
        throw new java.lang.RuntimeException("Unexpected type for bundle response code: " + obj.getClass().getName());
    }

    /* JADX WARN: Code restructure failed: missing block: B:34:?, code lost:
    
        return com.oddyarts.AurumBladeEXNative.a.a.d.x;
     */
    /*
        Code decompiled incorrectly, please refer to instructions dump.
        To view partially-correct add '--show-bad-code' argument
    */
    int a(com.oddyarts.AurumBladeEXNative.a.a.q r13, java.lang.String r14) {
        /*
            Method dump skipped, instructions count: 357
            To view this dump add '--comments-level debug' option
        */
        throw new UnsupportedOperationException("Method not decompiled: com.oddyarts.AurumBladeEXNative.a.a.d.a(com.oddyarts.AurumBladeEXNative.a.a.q, java.lang.String):int");
    }

    int a(java.lang.String str, com.oddyarts.AurumBladeEXNative.a.a.q qVar, java.util.List<java.lang.String> list) {
        c("Querying SKU details.");
        java.util.ArrayList<java.lang.String> arrayList = new java.util.ArrayList<>();
        arrayList.addAll(qVar.f(str));
        if (list != null) {
            for (java.lang.String str2 : list) {
                if (!arrayList.contains(str2)) {
                    arrayList.add(str2);
                }
            }
        }
        if (arrayList.size() == 0) {
            c("queryPrices: nothing to do because there are no SKUs.");
            return 0;
        }
        android.os.Bundle bundle = new android.os.Bundle();
        bundle.putStringArrayList(R, arrayList);
        android.os.Bundle a = this.i.a(3, this.h.getPackageName(), str, bundle);
        if (a.containsKey(H)) {
            java.util.Iterator<java.lang.String> it = a.getStringArrayList(H).iterator();
            while (it.hasNext()) {
                com.oddyarts.AurumBladeEXNative.a.a.t tVar = new com.oddyarts.AurumBladeEXNative.a.a.t(str, it.next());
                c("Got sku details: " + tVar);
                qVar.a(tVar);
            }
            return 0;
        }
        int a2 = a(a);
        if (a2 != 0) {
            c("getSkuDetails() failed: " + a(a2));
            return a2;
        }
        d("getSkuDetails() returned a bundle with neither an error nor a detail list.");
        return x;
    }

    public com.oddyarts.AurumBladeEXNative.a.a.q a(boolean z2, java.util.List<java.lang.String> list) {
        return a(z2, list, (java.util.List<java.lang.String>) null);
    }

    public com.oddyarts.AurumBladeEXNative.a.a.q a(boolean z2, java.util.List<java.lang.String> list, java.util.List<java.lang.String> list2) {
        int a;
        int a2;
        d();
        a("queryInventory");
        try {
            com.oddyarts.AurumBladeEXNative.a.a.q qVar = new com.oddyarts.AurumBladeEXNative.a.a.q();
            int a3 = a(qVar, P);
            if (a3 != 0) {
                throw new com.oddyarts.AurumBladeEXNative.a.a.c(a3, "Error refreshing inventory (querying owned items).");
            }
            if (z2 && (a2 = a(P, qVar, list)) != 0) {
                throw new com.oddyarts.AurumBladeEXNative.a.a.c(a2, "Error refreshing inventory (querying prices of items).");
            }
            if (this.e) {
                int a4 = a(qVar, Q);
                if (a4 != 0) {
                    throw new com.oddyarts.AurumBladeEXNative.a.a.c(a4, "Error refreshing inventory (querying owned subscriptions).");
                }
                if (z2 && (a = a(Q, qVar, list)) != 0) {
                    throw new com.oddyarts.AurumBladeEXNative.a.a.c(a, "Error refreshing inventory (querying prices of subscriptions).");
                }
            }
            return qVar;
        } catch (android.os.RemoteException e) {
            throw new com.oddyarts.AurumBladeEXNative.a.a.c(w, "Remote exception while refreshing inventory.", e);
        } catch (org.json.JSONException e2) {
            throw new com.oddyarts.AurumBladeEXNative.a.a.c(x, "Error parsing JSON response while refreshing inventory.", e2);
        }
    }

    public void a() {
        c("Disposing.");
        this.c = false;
        if (this.j != null) {
            c("Unbinding from service.");
            if (this.h != null) {
                this.h.unbindService(this.j);
            }
        }
        this.d = true;
        this.h = null;
        this.j = null;
        this.i = null;
        this.T = null;
    }

    public void a(android.app.Activity activity, java.lang.String str, int i, com.oddyarts.AurumBladeEXNative.a.a.m mVar) {
        a(activity, str, i, mVar, "");
    }

    public void a(android.app.Activity activity, java.lang.String str, int i, com.oddyarts.AurumBladeEXNative.a.a.m mVar, java.lang.String str2) {
        a(activity, str, P, i, mVar, str2);
    }

    /* JADX WARN: Unsupported multi-entry loop pattern (BACK_EDGE: B:21:0x00a7 -> B:16:0x002b). Please report as a decompilation issue!!! */
    /* JADX WARN: Unsupported multi-entry loop pattern (BACK_EDGE: B:22:0x00a9 -> B:16:0x002b). Please report as a decompilation issue!!! */
    /* JADX WARN: Unsupported multi-entry loop pattern (BACK_EDGE: B:25:0x0125 -> B:16:0x002b). Please report as a decompilation issue!!! */
    /* JADX WARN: Unsupported multi-entry loop pattern (BACK_EDGE: B:26:0x0127 -> B:16:0x002b). Please report as a decompilation issue!!! */
    public void a(android.app.Activity activity, java.lang.String str, java.lang.String str2, int i, com.oddyarts.AurumBladeEXNative.a.a.m mVar, java.lang.String str3) {
        d();
        a("launchPurchaseFlow");
        b("launchPurchaseFlow");
        if (str2.equals(Q) && !this.e) {
            com.oddyarts.AurumBladeEXNative.a.a.p pVar = new com.oddyarts.AurumBladeEXNative.a.a.p(E, "Subscriptions are not available.");
            c();
            if (mVar != null) {
                mVar.a(pVar, null);
                return;
            }
            return;
        }
        try {
            c("Constructing buy intent for " + str + ", item type: " + str2);
            android.os.Bundle a = this.i.a(3, this.h.getPackageName(), str, str2, str3);
            int a2 = a(a);
            if (a2 != 0) {
                d("Unable to buy item, Error response: " + a(a2));
                c();
                com.oddyarts.AurumBladeEXNative.a.a.p pVar2 = new com.oddyarts.AurumBladeEXNative.a.a.p(a2, "Unable to buy item");
                if (mVar != null) {
                    mVar.a(pVar2, null);
                }
            } else {
                android.app.PendingIntent pendingIntent = (android.app.PendingIntent) a.getParcelable(I);
                c("Launching buy intent for " + str + ". Request code: " + i);
                this.k = i;
                this.T = mVar;
                this.l = str2;
                android.content.IntentSender intentSender = pendingIntent.getIntentSender();
                android.content.Intent intent = new android.content.Intent();
                java.lang.Integer num = 0;
                int intValue = num.intValue();
                java.lang.Integer num2 = 0;
                int intValue2 = num2.intValue();
                java.lang.Integer num3 = 0;
                activity.startIntentSenderForResult(intentSender, i, intent, intValue, intValue2, num3.intValue());
            }
        } catch (android.content.IntentSender.SendIntentException e) {
            d("SendIntentException while launching purchase flow for sku " + str);
            e.printStackTrace();
            c();
            com.oddyarts.AurumBladeEXNative.a.a.p pVar3 = new com.oddyarts.AurumBladeEXNative.a.a.p(z, "Failed to send intent.");
            if (mVar != null) {
                mVar.a(pVar3, null);
            }
        } catch (android.os.RemoteException e2) {
            d("RemoteException while launching purchase flow for sku " + str);
            e2.printStackTrace();
            c();
            com.oddyarts.AurumBladeEXNative.a.a.p pVar4 = new com.oddyarts.AurumBladeEXNative.a.a.p(w, "Remote exception while starting purchase flow");
            if (mVar != null) {
                mVar.a(pVar4, null);
            }
        }
    }

    public void a(com.oddyarts.AurumBladeEXNative.a.a.n nVar) {
        d();
        if (this.c) {
            throw new java.lang.IllegalStateException("IAB helper is already set up.");
        }
        c("Starting in-app billing setup.");
        this.j = new com.oddyarts.AurumBladeEXNative.a.a.e(this, nVar);
        android.content.Intent intent = new android.content.Intent("com.android.vending.billing.InAppBillingService.BIND");
        intent.setPackage("com.android.vending");
        if (!this.h.getPackageManager().queryIntentServices(intent, 0).isEmpty()) {
            this.h.bindService(intent, this.j, 1);
        } else if (nVar != null) {
            nVar.a(new com.oddyarts.AurumBladeEXNative.a.a.p(3, "Billing service unavailable on device."));
        }
    }

    public void a(com.oddyarts.AurumBladeEXNative.a.a.o oVar) {
        a(true, (java.util.List<java.lang.String>) null, oVar);
    }

    void a(com.oddyarts.AurumBladeEXNative.a.a.r rVar) {
        d();
        a("consume");
        if (!rVar.a.equals(P)) {
            throw new com.oddyarts.AurumBladeEXNative.a.a.c(F, "Items of type '" + rVar.a + "' can't be consumed.");
        }
        try {
            java.lang.String h = rVar.h();
            java.lang.String d = rVar.d();
            if (h == null || h.equals("")) {
                d("Can't consume " + d + ". No token.");
                throw new com.oddyarts.AurumBladeEXNative.a.a.c(C, "PurchaseInfo is missing token for sku: " + d + " " + rVar);
            }
            c("Consuming sku: " + d + ", token: " + h);
            int b = this.i.b(3, this.h.getPackageName(), h);
            if (b == 0) {
                c("Successfully consumed sku: " + d);
            } else {
                c("Error consuming consuming sku " + d + ". " + a(b));
                throw new com.oddyarts.AurumBladeEXNative.a.a.c(b, "Error consuming sku " + d);
            }
        } catch (android.os.RemoteException e) {
            throw new com.oddyarts.AurumBladeEXNative.a.a.c(w, "Remote exception while consuming. PurchaseInfo: " + rVar, e);
        }
    }

    public void a(com.oddyarts.AurumBladeEXNative.a.a.r rVar, com.oddyarts.AurumBladeEXNative.a.a.k kVar) {
        d();
        a("consume");
        java.util.ArrayList arrayList = new java.util.ArrayList();
        arrayList.add(rVar);
        a(arrayList, kVar, (com.oddyarts.AurumBladeEXNative.a.a.l) null);
    }

    void a(java.lang.String str) {
        if (this.c) {
            return;
        }
        d("Illegal state for operation (" + str + "): IAB helper is not set up.");
        throw new java.lang.IllegalStateException("IAB helper is not set up. Can't perform operation: " + str);
    }

    void a(java.util.List<com.oddyarts.AurumBladeEXNative.a.a.r> list, com.oddyarts.AurumBladeEXNative.a.a.k kVar, com.oddyarts.AurumBladeEXNative.a.a.l lVar) {
        android.os.Handler handler = new android.os.Handler();
        b("consume");
        new java.lang.Thread(new com.oddyarts.AurumBladeEXNative.a.a.h(this, list, kVar, handler, lVar)).start();
    }

    public void a(java.util.List<com.oddyarts.AurumBladeEXNative.a.a.r> list, com.oddyarts.AurumBladeEXNative.a.a.l lVar) {
        d();
        a("consume");
        a(list, (com.oddyarts.AurumBladeEXNative.a.a.k) null, lVar);
    }

    public void a(boolean z2) {
        d();
        this.a = z2;
    }

    public void a(boolean z2, com.oddyarts.AurumBladeEXNative.a.a.o oVar) {
        a(z2, (java.util.List<java.lang.String>) null, oVar);
    }

    public void a(boolean z2, java.lang.String str) {
        d();
        this.a = z2;
        this.b = str;
    }

    public void a(boolean z2, java.util.List<java.lang.String> list, com.oddyarts.AurumBladeEXNative.a.a.o oVar) {
        android.os.Handler handler = new android.os.Handler();
        d();
        a("queryInventory");
        b("refresh inventory");
        new java.lang.Thread(new com.oddyarts.AurumBladeEXNative.a.a.f(this, z2, list, oVar, handler)).start();
    }

    public boolean a(int i, int i2, android.content.Intent intent) {
        if (i != this.k) {
            return false;
        }
        d();
        a("handleActivityResult");
        c();
        if (intent == null) {
            d("Null data in IAB activity result.");
            com.oddyarts.AurumBladeEXNative.a.a.p pVar = new com.oddyarts.AurumBladeEXNative.a.a.p(x, "Null data in IAB result");
            if (this.T != null) {
                this.T.a(pVar, null);
            }
            return true;
        }
        int a = a(intent);
        java.lang.String stringExtra = intent.getStringExtra(J);
        java.lang.String stringExtra2 = intent.getStringExtra(K);
        if (i2 == -1 && a == 0) {
            c("Successful resultcode from purchase activity.");
            c("Purchase data: " + stringExtra);
            c("Data signature: " + stringExtra2);
            c("Extras: " + intent.getExtras());
            c("Expected item type: " + this.l);
            if (stringExtra == null || stringExtra2 == null) {
                d("BUG: either purchaseData or dataSignature is null.");
                c("Extras: " + intent.getExtras().toString());
                com.oddyarts.AurumBladeEXNative.a.a.p pVar2 = new com.oddyarts.AurumBladeEXNative.a.a.p(D, "IAB returned null purchaseData or dataSignature");
                if (this.T != null) {
                    this.T.a(pVar2, null);
                }
                return true;
            }
            try {
                com.oddyarts.AurumBladeEXNative.a.a.r rVar = new com.oddyarts.AurumBladeEXNative.a.a.r(this.l, stringExtra, stringExtra2);
                java.lang.String d = rVar.d();
                if (!com.oddyarts.AurumBladeEXNative.a.a.s.a(this.m, stringExtra, stringExtra2)) {
                    d("Purchase signature verification FAILED for sku " + d);
                    com.oddyarts.AurumBladeEXNative.a.a.p pVar3 = new com.oddyarts.AurumBladeEXNative.a.a.p(y, "Signature verification failed for sku " + d);
                    if (this.T != null) {
                        this.T.a(pVar3, rVar);
                    }
                    return true;
                }
                c("Purchase signature successfully verified.");
                if (this.T != null) {
                    this.T.a(new com.oddyarts.AurumBladeEXNative.a.a.p(0, "Success"), rVar);
                }
            } catch (org.json.JSONException e) {
                d("Failed to parse purchase data.");
                e.printStackTrace();
                com.oddyarts.AurumBladeEXNative.a.a.p pVar4 = new com.oddyarts.AurumBladeEXNative.a.a.p(x, "Failed to parse purchase data.");
                if (this.T != null) {
                    this.T.a(pVar4, null);
                }
                return true;
            }
        } else if (i2 == -1) {
            c("Result code was OK but in-app billing response was not OK: " + a(a));
            if (this.T != null) {
                this.T.a(new com.oddyarts.AurumBladeEXNative.a.a.p(a, "Problem purchashing item."), null);
            }
        } else if (i2 == 0) {
            c("Purchase canceled - Response: " + a(a));
            com.oddyarts.AurumBladeEXNative.a.a.p pVar5 = new com.oddyarts.AurumBladeEXNative.a.a.p(A, "User canceled.");
            if (this.T != null) {
                this.T.a(pVar5, null);
            }
        } else {
            d("Purchase failed. Result code: " + java.lang.Integer.toString(i2) + ". Response: " + a(a));
            com.oddyarts.AurumBladeEXNative.a.a.p pVar6 = new com.oddyarts.AurumBladeEXNative.a.a.p(B, "Unknown purchase response.");
            if (this.T != null) {
                this.T.a(pVar6, null);
            }
        }
        return true;
    }

    public void b(android.app.Activity activity, java.lang.String str, int i, com.oddyarts.AurumBladeEXNative.a.a.m mVar) {
        b(activity, str, i, mVar, "");
    }

    public void b(android.app.Activity activity, java.lang.String str, int i, com.oddyarts.AurumBladeEXNative.a.a.m mVar, java.lang.String str2) {
        a(activity, str, Q, i, mVar, str2);
    }

    void b(java.lang.String str) {
        if (this.f) {
            throw new java.lang.IllegalStateException("Can't start async operation (" + str + ") because another async operation(" + this.g + ") is in progress.");
        }
        this.g = str;
        this.f = true;
        c("Starting async operation: " + str);
    }

    public boolean b() {
        d();
        return this.e;
    }

    public void c() {
        c("Ending async operation: " + this.g);
        this.g = "";
        this.f = false;
    }

    void c(java.lang.String str) {
        if (this.a) {
            android.util.Log.d(this.b, str);
        }
    }

    void d(java.lang.String str) {
        android.util.Log.e(this.b, "In-app billing error: " + str);
    }

    void e(java.lang.String str) {
        android.util.Log.w(this.b, "In-app billing warning: " + str);
    }
}
