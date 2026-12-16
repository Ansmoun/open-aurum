package com.oddyarts.AurumBladeEXNative;

/* loaded from: /workspace/github__Ansmoun__open-aurum/extracted/classes.dex */
public class Natives {
    private static int[] m_anEffectSoundID;
    static boolean m_bCheckPlayingBGM;
    private static com.oddyarts.AurumBladeEXNative.p m_cBGMPlayer;
    private static android.content.Context m_cContext;
    private static com.oddyarts.AurumBladeEXNative.r m_cEffectPlayer;
    private static android.graphics.Typeface m_cFont;
    private static com.oddyarts.AurumBladeEXNative.AurumBladeEXNativeActivity m_cMainActivity;
    private static com.oddyarts.AurumBladeEXNative.q m_cNet;
    private static android.os.Vibrator m_cVib;
    private static java.lang.String m_szSecurityKey;
    private int m_nScrHeight;
    private int m_nScrWidth;

    static {
        java.lang.System.loadLibrary("GameNDKLIB");
        m_cContext = null;
        m_szSecurityKey = null;
        m_bCheckPlayingBGM = false;
    }

    public Natives(android.content.Context context, int i, int i2) {
        this.m_nScrWidth = 0;
        this.m_nScrHeight = 0;
        m_cContext = context;
        m_cMainActivity = (com.oddyarts.AurumBladeEXNative.AurumBladeEXNativeActivity) m_cContext;
        this.m_nScrWidth = i;
        this.m_nScrHeight = i2;
        m_cBGMPlayer = new com.oddyarts.AurumBladeEXNative.p(m_cContext);
        m_cEffectPlayer = new com.oddyarts.AurumBladeEXNative.r(m_cContext);
        m_anEffectSoundID = new int[32];
        for (int i3 = 0; i3 < 32; i3++) {
            m_anEffectSoundID[i3] = -1;
        }
        m_cVib = (android.os.Vibrator) m_cContext.getSystemService("vibrator");
        m_cNet = new com.oddyarts.AurumBladeEXNative.q();
        m_cFont = android.graphics.Typeface.DEFAULT;
        nativeStart(i, i2);
    }

    public static boolean CheckNumber(java.lang.String str) {
        if (str.equals("")) {
            return false;
        }
        for (int i = 0; i < str.length(); i++) {
            char charAt = str.charAt(i);
            if (charAt < '0' || charAt > ':') {
                return false;
            }
        }
        return true;
    }

    public static boolean callPopup(java.lang.String str) {
        m_cMainActivity.e(str);
        m_cMainActivity.a(0);
        return true;
    }

    public static boolean callWebBrowser(java.lang.String str) {
        m_cMainActivity.g(str);
        m_cMainActivity.a(2);
        return true;
    }

    public static boolean callWebView(int i, java.lang.String str) {
        m_cMainActivity.a(i, str);
        m_cMainActivity.a(1);
        return true;
    }

    public static int checkNetworkStatus() {
        android.net.ConnectivityManager connectivityManager = (android.net.ConnectivityManager) m_cMainActivity.getSystemService("connectivity");
        android.net.NetworkInfo networkInfo = connectivityManager.getNetworkInfo(1);
        boolean isConnected = networkInfo == null ? false : networkInfo.isConnected();
        android.net.NetworkInfo networkInfo2 = connectivityManager.getNetworkInfo(0);
        boolean isConnected2 = networkInfo2 == null ? false : networkInfo2.isConnected();
        if (isConnected && isConnected2) {
            return 2;
        }
        if (isConnected) {
            return 0;
        }
        return isConnected2 ? 1 : 3;
    }

    private static boolean checkReadPhonePermission() {
        return m_cContext.checkCallingOrSelfPermission("android.permission.READ_PHONE_STATE") == 0;
    }

    public static android.graphics.Bitmap createANSIMultiTextImage(byte[] bArr, int i, int i2, int i3, int i4, int i5) {
        java.lang.String str;
        android.graphics.Paint.Align align;
        int i6;
        int[][] iArr = (int[][]) java.lang.reflect.Array.newInstance((java.lang.Class<?>) java.lang.Integer.TYPE, 20, 2);
        try {
            str = m_cMainActivity.c() == 2 ? new java.lang.String(bArr, "Shift_JIS") : new java.lang.String(bArr, "KSC5601");
        } catch (java.lang.Exception e) {
            android.util.Log.e("createANSIMultiTextImage()", "Exception : " + e);
            str = null;
        }
        switch (i5) {
            case 1:
            case 4:
            case 7:
                i6 = i3 >> 1;
                align = android.graphics.Paint.Align.CENTER;
                break;
            case 2:
            case 5:
            case 8:
                align = android.graphics.Paint.Align.RIGHT;
                i6 = i3;
                break;
            case 3:
            case 6:
            default:
                i6 = 0;
                align = android.graphics.Paint.Align.LEFT;
                break;
        }
        android.graphics.Paint paint = new android.graphics.Paint();
        paint.setAntiAlias(true);
        paint.setXfermode(new android.graphics.PorterDuffXfermode(android.graphics.PorterDuff.Mode.SRC));
        paint.setTypeface(m_cFont);
        paint.setTextSize(i2);
        paint.setTextAlign(align);
        paint.setColor(i);
        int multiLineCount = getMultiLineCount(str, i3, paint, iArr);
        int i7 = -((int) paint.ascent());
        int descent = (int) paint.descent();
        if (i4 < 0) {
            i4 = descent;
        }
        android.graphics.Bitmap createBitmap = android.graphics.Bitmap.createBitmap(i3, (((descent + i7) + i4) * multiLineCount) - i4, android.graphics.Bitmap.Config.ARGB_8888);
        android.graphics.Canvas canvas = new android.graphics.Canvas(createBitmap);
        for (int i8 = 0; i8 < multiLineCount; i8++) {
            if (iArr[i8][1] <= str.length()) {
                canvas.drawText(str, iArr[i8][0], iArr[i8][1], i6, (r13 * i8) + i7, paint);
            }
        }
        return createBitmap;
    }

    public static android.graphics.Bitmap createANSITextImage(byte[] bArr, int i, int i2) {
        java.lang.String str;
        try {
            str = m_cMainActivity.c() == 2 ? new java.lang.String(bArr, "Shift_JIS") : new java.lang.String(bArr, "KSC5601");
        } catch (java.lang.Exception e) {
            android.util.Log.e("createANSITextImage()", "Exception : " + e);
            str = null;
        }
        android.graphics.Paint paint = new android.graphics.Paint();
        paint.setAntiAlias(true);
        paint.setXfermode(new android.graphics.PorterDuffXfermode(android.graphics.PorterDuff.Mode.SRC));
        paint.setTypeface(m_cFont);
        paint.setTextSize(i2);
        paint.setTextAlign(android.graphics.Paint.Align.CENTER);
        paint.setColor(i);
        int ceil = (int) java.lang.Math.ceil(paint.measureText(str));
        int i3 = -((int) paint.ascent());
        android.graphics.Bitmap createBitmap = android.graphics.Bitmap.createBitmap(ceil, ((int) paint.descent()) + i3, android.graphics.Bitmap.Config.ARGB_8888);
        new android.graphics.Canvas(createBitmap).drawText(str, ceil * 0.5f, i3, paint);
        return createBitmap;
    }

    public static android.graphics.Bitmap createASCIIMultiTextImage(byte[] bArr, int i, int i2, int i3, int i4) {
        java.lang.String str;
        android.graphics.Paint.Align align;
        int i5;
        int[][] iArr = (int[][]) java.lang.reflect.Array.newInstance((java.lang.Class<?>) java.lang.Integer.TYPE, 20, 2);
        try {
            str = m_cMainActivity.c() == 2 ? new java.lang.String(bArr, "Shift_JIS") : new java.lang.String(bArr, "KSC5601");
        } catch (java.lang.Exception e) {
            android.util.Log.e("createASCIIMultiTextImage()", "Exception : " + e);
            str = null;
        }
        switch (i4) {
            case 1:
                i5 = i3 >> 1;
                align = android.graphics.Paint.Align.CENTER;
                break;
            case 2:
                align = android.graphics.Paint.Align.RIGHT;
                i5 = i3;
                break;
            default:
                i5 = 0;
                align = android.graphics.Paint.Align.LEFT;
                break;
        }
        android.graphics.Paint paint = new android.graphics.Paint();
        paint.setAntiAlias(true);
        paint.setXfermode(new android.graphics.PorterDuffXfermode(android.graphics.PorterDuff.Mode.SRC));
        paint.setTypeface(m_cFont);
        paint.setTextSize(i2);
        paint.setTextAlign(align);
        paint.setColor(i);
        int multiLineCount = getMultiLineCount(str, i3, paint, iArr);
        android.graphics.Bitmap createBitmap = android.graphics.Bitmap.createBitmap(i3, ((int) java.lang.Math.ceil(paint.getFontSpacing())) * multiLineCount, android.graphics.Bitmap.Config.ARGB_8888);
        android.graphics.Canvas canvas = new android.graphics.Canvas(createBitmap);
        for (int i6 = 0; i6 < multiLineCount; i6++) {
            if (iArr[i6][1] <= str.length()) {
                canvas.drawText(str, iArr[i6][0], iArr[i6][1], i5, (-paint.ascent()) + (r13 * i6), paint);
            }
        }
        return createBitmap;
    }

    public static android.graphics.Bitmap createASCIITextImage(byte[] bArr, int i, int i2) {
        java.lang.String str;
        try {
            str = m_cMainActivity.c() == 2 ? new java.lang.String(bArr, "Shift_JIS") : new java.lang.String(bArr, "KSC5601");
        } catch (java.lang.Exception e) {
            android.util.Log.e("createASCIITextImage()", "Exception : " + e);
            str = null;
        }
        android.graphics.Paint paint = new android.graphics.Paint();
        paint.setAntiAlias(true);
        paint.setXfermode(new android.graphics.PorterDuffXfermode(android.graphics.PorterDuff.Mode.SRC));
        paint.setTypeface(m_cFont);
        paint.setTextSize(i2);
        paint.setTextAlign(android.graphics.Paint.Align.CENTER);
        paint.setColor(i);
        int ceil = (int) java.lang.Math.ceil(paint.measureText(str));
        android.graphics.Bitmap createBitmap = android.graphics.Bitmap.createBitmap(ceil, (int) java.lang.Math.ceil(paint.getFontSpacing()), android.graphics.Bitmap.Config.ARGB_8888);
        new android.graphics.Canvas(createBitmap).drawText(str, ceil * 0.5f, -paint.ascent(), paint);
        return createBitmap;
    }

    public static android.graphics.Bitmap createBitmapBuffer(int i, int i2) {
        return android.graphics.Bitmap.createBitmap(i, i2, android.graphics.Bitmap.Config.ARGB_8888);
    }

    public static android.graphics.Bitmap createBitmapImage(java.lang.String str) {
        android.graphics.Bitmap makeBitmapImage = makeBitmapImage(str);
        if (makeBitmapImage.getConfig() == android.graphics.Bitmap.Config.ARGB_8888) {
            return makeBitmapImage;
        }
        android.graphics.Bitmap copy = makeBitmapImage.copy(android.graphics.Bitmap.Config.ARGB_8888, false);
        makeBitmapImage.recycle();
        return copy;
    }

    public static android.graphics.Bitmap createDataImage(byte[] bArr) {
        android.graphics.Bitmap decodeByteArray = android.graphics.BitmapFactory.decodeByteArray(bArr, 0, bArr.length);
        if (decodeByteArray.getConfig() == android.graphics.Bitmap.Config.ARGB_8888) {
            return decodeByteArray;
        }
        android.graphics.Bitmap copy = decodeByteArray.copy(android.graphics.Bitmap.Config.ARGB_8888, false);
        decodeByteArray.recycle();
        return copy;
    }

    public static android.graphics.Bitmap createSubImage(java.lang.String str, int i, int i2, int i3, int i4) {
        android.graphics.Bitmap makeBitmapImage = makeBitmapImage(str);
        android.graphics.Bitmap createBitmap = android.graphics.Bitmap.createBitmap(makeBitmapImage, i, i2, i3, i4);
        makeBitmapImage.recycle();
        return createBitmap;
    }

    public static android.graphics.Bitmap createSubImageByImage(android.graphics.Bitmap bitmap, int i, int i2, int i3, int i4) {
        return android.graphics.Bitmap.createBitmap(bitmap, i, i2, i3, i4);
    }

    public static android.graphics.Bitmap createUTFMultiTextImage(java.lang.String str, int i, int i2, int i3, int i4, int i5) {
        android.graphics.Paint.Align align;
        int i6;
        int[][] iArr = (int[][]) java.lang.reflect.Array.newInstance((java.lang.Class<?>) java.lang.Integer.TYPE, 40, 2);
        switch (i5) {
            case 1:
            case 4:
            case 7:
                i6 = i3 >> 1;
                align = android.graphics.Paint.Align.CENTER;
                break;
            case 2:
            case 5:
            case 8:
                align = android.graphics.Paint.Align.RIGHT;
                i6 = i3;
                break;
            case 3:
            case 6:
            default:
                i6 = 0;
                align = android.graphics.Paint.Align.LEFT;
                break;
        }
        android.graphics.Paint paint = new android.graphics.Paint();
        paint.setAntiAlias(true);
        paint.setXfermode(new android.graphics.PorterDuffXfermode(android.graphics.PorterDuff.Mode.SRC));
        paint.setTypeface(m_cFont);
        paint.setTextSize(i2);
        paint.setTextAlign(align);
        paint.setColor(i);
        int multiLineCount = getMultiLineCount(str, i3, paint, iArr);
        int i7 = -((int) paint.ascent());
        int descent = (int) paint.descent();
        if (i4 < 0) {
            i4 = descent;
        }
        android.graphics.Bitmap createBitmap = android.graphics.Bitmap.createBitmap(i3, (((descent + i7) + i4) * multiLineCount) - i4, android.graphics.Bitmap.Config.ARGB_8888);
        android.graphics.Canvas canvas = new android.graphics.Canvas(createBitmap);
        for (int i8 = 0; i8 < multiLineCount; i8++) {
            if (iArr[i8][1] <= str.length()) {
                canvas.drawText(str, iArr[i8][0], iArr[i8][1], i6, (i8 * r13) + i7, paint);
            }
        }
        return createBitmap;
    }

    public static android.graphics.Bitmap createUTFTextImage(java.lang.String str, int i, int i2) {
        android.graphics.Paint paint = new android.graphics.Paint();
        paint.setAntiAlias(true);
        paint.setXfermode(new android.graphics.PorterDuffXfermode(android.graphics.PorterDuff.Mode.SRC));
        paint.setTypeface(m_cFont);
        paint.setTextSize(i2);
        paint.setTextAlign(android.graphics.Paint.Align.CENTER);
        paint.setColor(i);
        int ceil = (int) java.lang.Math.ceil(paint.measureText(str));
        int i3 = -((int) paint.ascent());
        android.graphics.Bitmap createBitmap = android.graphics.Bitmap.createBitmap(ceil, ((int) paint.descent()) + i3, android.graphics.Bitmap.Config.ARGB_8888);
        new android.graphics.Canvas(createBitmap).drawText(str, ceil * 0.5f, i3, paint);
        return createBitmap;
    }

    public static int getANSIMultiStringHeight(byte[] bArr, int i, int i2, int i3) {
        java.lang.String str;
        int[][] iArr = (int[][]) java.lang.reflect.Array.newInstance((java.lang.Class<?>) java.lang.Integer.TYPE, 20, 2);
        try {
            str = m_cMainActivity.c() == 2 ? new java.lang.String(bArr, "Shift_JIS") : new java.lang.String(bArr, "KSC5601");
        } catch (java.lang.Exception e) {
            android.util.Log.e("getANSIMultiStringHeight()", "Exception : " + e);
            str = null;
        }
        android.graphics.Paint paint = new android.graphics.Paint();
        paint.setTextSize(i);
        int multiLineCount = getMultiLineCount(str, i2, paint, iArr);
        int i4 = -((int) paint.ascent());
        int descent = (int) paint.descent();
        if (i3 < 0) {
            i3 = descent;
        }
        return (((descent + i4) + i3) * multiLineCount) - i3;
    }

    public static int getANSIStringWidth(byte[] bArr, int i) {
        java.lang.String str;
        try {
            str = m_cMainActivity.c() == 2 ? new java.lang.String(bArr, "Shift_JIS") : new java.lang.String(bArr, "KSC5601");
        } catch (java.lang.Exception e) {
            android.util.Log.e("getANSIStringWidth()", "Exception : " + e);
            str = null;
        }
        android.graphics.Paint paint = new android.graphics.Paint();
        paint.setTextSize(i);
        paint.setTextAlign(android.graphics.Paint.Align.CENTER);
        return (int) java.lang.Math.ceil(paint.measureText(str));
    }

    public static int getASCIIMultiStringHeight(byte[] bArr, int i, int i2) {
        java.lang.String str;
        int[][] iArr = (int[][]) java.lang.reflect.Array.newInstance((java.lang.Class<?>) java.lang.Integer.TYPE, 20, 2);
        try {
            str = m_cMainActivity.c() == 2 ? new java.lang.String(bArr, "Shift_JIS") : new java.lang.String(bArr, "KSC5601");
        } catch (java.lang.Exception e) {
            android.util.Log.e("getASCIIMultiStringHeight()", "Exception : " + e);
            str = null;
        }
        android.graphics.Paint paint = new android.graphics.Paint();
        paint.setTextSize(i);
        return getMultiLineCount(str, i2, paint, iArr) * ((int) java.lang.Math.ceil(paint.getFontSpacing()));
    }

    public static int getASCIIStringWidth(byte[] bArr, int i) {
        java.lang.String str;
        try {
            str = m_cMainActivity.c() == 2 ? new java.lang.String(bArr, "Shift_JIS") : new java.lang.String(bArr, "KSC5601");
        } catch (java.lang.Exception e) {
            android.util.Log.e("getASCIIStringWidth()", "Exception : " + e);
            str = null;
        }
        android.graphics.Paint paint = new android.graphics.Paint();
        paint.setTextSize(i);
        paint.setTextAlign(android.graphics.Paint.Align.CENTER);
        return (int) java.lang.Math.ceil(paint.measureText(str));
    }

    public static byte[] getCountryCode() {
        java.lang.String country = m_cMainActivity.getResources().getConfiguration().locale.getCountry();
        if (country == null) {
            country = "null";
        }
        return country.getBytes();
    }

    public static byte[] getDeviceID() {
        android.telephony.TelephonyManager telephonyManager;
        java.lang.String deviceId;
        if (checkReadPhonePermission()) {
            try {
                telephonyManager = (android.telephony.TelephonyManager) m_cContext.getSystemService("phone");
            } catch (java.lang.Exception e) {
                telephonyManager = null;
            }
        } else {
            telephonyManager = null;
        }
        if (telephonyManager == null) {
            deviceId = "null";
        } else {
            deviceId = telephonyManager.getDeviceId();
            if (deviceId == null) {
                deviceId = "null";
            }
        }
        return deviceId.getBytes();
    }

    public static int getFileSize(java.lang.String str) {
        java.io.FileInputStream fileInputStream;
        java.lang.Throwable th;
        java.io.FileInputStream fileInputStream2 = null;
        try {
            fileInputStream = m_cContext.openFileInput(str);
        } catch (java.lang.Exception e) {
        } catch (java.lang.Throwable th2) {
            fileInputStream = null;
            th = th2;
        }
        try {
            int available = fileInputStream.available();
            try {
                fileInputStream.close();
                return available;
            } catch (java.lang.Exception e2) {
                return -1;
            }
        } catch (java.lang.Exception e3) {
            fileInputStream2 = fileInputStream;
            try {
                fileInputStream2.close();
                return -1;
            } catch (java.lang.Exception e4) {
                return -1;
            }
        } catch (java.lang.Throwable th3) {
            th = th3;
            try {
                fileInputStream.close();
                throw th;
            } catch (java.lang.Exception e5) {
                return -1;
            }
        }
    }

    public static byte[] getLanguageCode() {
        java.lang.String locale = m_cMainActivity.getResources().getConfiguration().locale.toString();
        if (locale == null) {
            locale = "null";
        }
        return locale.getBytes();
    }

    public static byte[] getLocalizedStr(java.lang.String str) {
        try {
            int identifier = CheckNumber(str) ? 0 : m_cMainActivity.getResources().getIdentifier(str, "string", m_cMainActivity.getPackageName());
            if (identifier != 0) {
                str = m_cMainActivity.getResources().getString(identifier);
            }
        } catch (java.lang.Exception e) {
            java.lang.System.out.println("getLocaliezedString(), Exception : " + e);
            str = null;
        }
        return str.getBytes();
    }

    private static int getMultiLineCount(java.lang.String str, int i, android.graphics.Paint paint, int[][] iArr) {
        int length = str.length();
        int i2 = 0;
        int i3 = 0;
        int i4 = 0;
        do {
            if (str.charAt(i3) == '\n' || str.charAt(i3) == '|') {
                iArr[i2][0] = i4;
                iArr[i2][1] = i3;
                i2++;
                i4 = i3 + 1;
            } else if (paint.measureText(str, i4, i3 + 1) > i) {
                if (m_cMainActivity.c() == 0) {
                    int i5 = i3;
                    while (true) {
                        if (str.charAt(i5) == ' ') {
                            break;
                        }
                        i5--;
                        if (i5 < 0) {
                            i5 = i3 - 1;
                            break;
                        }
                    }
                    i3 = i5 + 1;
                }
                iArr[i2][0] = i4;
                iArr[i2][1] = i3;
                i2++;
                i4 = i3;
            }
            i3++;
        } while (i3 < length);
        iArr[i2][0] = i4;
        iArr[i2][1] = i3;
        return i2 + 1;
    }

    public static byte[] getPhoneModel() {
        java.lang.String str = android.os.Build.MODEL;
        if (str == null) {
            str = "null";
        }
        return str.getBytes();
    }

    public static byte[] getPhoneNumber() {
        android.telephony.TelephonyManager telephonyManager;
        java.lang.String replace;
        if (isAirplaneModeOn()) {
            telephonyManager = null;
        } else if (checkReadPhonePermission()) {
            try {
                telephonyManager = (android.telephony.TelephonyManager) m_cContext.getSystemService("phone");
            } catch (java.lang.Exception e) {
                telephonyManager = null;
            }
        } else {
            telephonyManager = null;
        }
        if (telephonyManager == null) {
            replace = "null";
        } else {
            java.lang.String line1Number = telephonyManager.getLine1Number();
            replace = line1Number == null ? "null" : line1Number.replace("-", "").replace("+82", "0");
        }
        return replace.getBytes();
    }

    public static byte[] getPlatformVersion() {
        java.lang.String str = android.os.Build.VERSION.RELEASE;
        if (str == null) {
            str = "null";
        }
        return str.getBytes();
    }

    public static byte[] getResourceData(java.lang.String str) {
        java.io.InputStream inputStream;
        java.lang.Exception e;
        byte[] bArr;
        try {
            inputStream = m_cContext.getAssets().open(str);
            try {
                try {
                    bArr = new byte[inputStream.available()];
                } catch (java.lang.Exception e2) {
                    bArr = null;
                    e = e2;
                }
                try {
                    inputStream.read(bArr);
                    try {
                        inputStream.close();
                    } catch (java.io.IOException e3) {
                        android.util.Log.e("getResourceData()", "IOException : " + e3);
                    }
                } catch (java.lang.Exception e4) {
                    e = e4;
                    android.util.Log.e("getResourceData()", "Exception : " + e);
                    try {
                        inputStream.close();
                    } catch (java.io.IOException e5) {
                        android.util.Log.e("getResourceData()", "IOException : " + e5);
                    }
                    return bArr;
                }
            } catch (java.lang.Throwable th) {
                th = th;
                try {
                    inputStream.close();
                } catch (java.io.IOException e6) {
                    android.util.Log.e("getResourceData()", "IOException : " + e6);
                }
                throw th;
            }
        } catch (java.lang.Exception e7) {
            inputStream = null;
            e = e7;
            bArr = null;
        } catch (java.lang.Throwable th2) {
            th = th2;
            inputStream = null;
            inputStream.close();
            throw th;
        }
        return bArr;
    }

    public static int getResourceSize(java.lang.String str) {
        java.io.InputStream inputStream = null;
        int i = 0;
        try {
            inputStream = m_cContext.getAssets().open(str);
            i = inputStream.available();
            if (inputStream != null) {
                try {
                    inputStream.close();
                } catch (java.io.IOException e) {
                }
            }
        } catch (java.lang.Exception e2) {
            if (inputStream != null) {
                try {
                    inputStream.close();
                } catch (java.io.IOException e3) {
                }
            }
        } catch (java.lang.Throwable th) {
            if (inputStream != null) {
                try {
                    inputStream.close();
                } catch (java.io.IOException e4) {
                }
            }
            throw th;
        }
        return i;
    }

    public static java.lang.String getSecurityKey() {
        return m_szSecurityKey;
    }

    public static int getSharedPreference(java.lang.String str) {
        return m_cContext.getSharedPreferences(m_cMainActivity.getPackageName(), 0).getInt("shareFlag", 0);
    }

    public static int getUTFMultiStringHeight(java.lang.String str, int i, int i2, int i3) {
        int[][] iArr = (int[][]) java.lang.reflect.Array.newInstance((java.lang.Class<?>) java.lang.Integer.TYPE, 40, 2);
        android.graphics.Paint paint = new android.graphics.Paint();
        paint.setTextSize(i);
        int multiLineCount = getMultiLineCount(str, i2, paint, iArr);
        int i4 = -((int) paint.ascent());
        int descent = (int) paint.descent();
        if (i3 < 0) {
            i3 = descent;
        }
        return (((descent + i4) + i3) * multiLineCount) - i3;
    }

    public static byte[] getUTFString(byte[] bArr) {
        java.lang.String str;
        try {
            str = m_cMainActivity.c() == 2 ? new java.lang.String(bArr, "Shift_JIS") : new java.lang.String(bArr, "KSC5601");
        } catch (java.lang.Exception e) {
            android.util.Log.e("getUTFString()", "Exception : " + e);
            str = null;
        }
        return str.getBytes();
    }

    public static int getUTFStringWidth(java.lang.String str, int i) {
        android.graphics.Paint paint = new android.graphics.Paint();
        paint.setTextSize(i);
        paint.setTextAlign(android.graphics.Paint.Align.CENTER);
        return (int) java.lang.Math.ceil(paint.measureText(str));
    }

    private static boolean isAirplaneModeOn() {
        try {
            java.lang.Class<?> cls = java.lang.Class.forName("android.provider.Settings$Global");
            java.lang.reflect.Field field = cls.getField("AIRPLANE_MODE_ON");
            if (field != null) {
                return ((java.lang.Integer) cls.getMethod("getInt", android.content.ContentResolver.class, java.lang.String.class, java.lang.Integer.TYPE).invoke(cls, m_cContext.getContentResolver(), (java.lang.String) field.get(cls), 0)).intValue() != 0;
            }
        } catch (java.lang.Exception e) {
            java.lang.System.out.println("isAirplaneModeOn()-1 - Exception : " + e);
        }
        try {
            java.lang.Class<?> cls2 = java.lang.Class.forName("android.provider.Settings$System");
            java.lang.reflect.Field field2 = cls2.getField("AIRPLANE_MODE_ON");
            if (field2 != null) {
                return ((java.lang.Integer) cls2.getMethod("getInt", android.content.ContentResolver.class, java.lang.String.class, java.lang.Integer.TYPE).invoke(cls2, m_cContext.getContentResolver(), (java.lang.String) field2.get(cls2), 0)).intValue() != 0;
            }
        } catch (java.lang.Exception e2) {
            java.lang.System.out.println("isAirplaneModeOn()-2 - Exception : " + e2);
        }
        return false;
    }

    public static boolean isPlayingBGM() {
        return m_cBGMPlayer.c();
    }

    public static void loadBGMResource(int i) {
        m_cBGMPlayer.b(i);
    }

    public static byte[] loadData(java.lang.String str) {
        java.io.FileInputStream fileInputStream;
        try {
            fileInputStream = m_cContext.openFileInput(str);
            try {
                try {
                    int available = fileInputStream.available();
                    byte[] bArr = new byte[available];
                    fileInputStream.read(bArr, 0, available);
                    try {
                        fileInputStream.close();
                        return bArr;
                    } catch (java.lang.Exception e) {
                        android.util.Log.e("loadData()", "Exception-2 : " + e);
                        return null;
                    }
                } catch (java.lang.Exception e2) {
                    e = e2;
                    android.util.Log.e("loadData()", "Exception-1 : " + e);
                    try {
                        fileInputStream.close();
                        return null;
                    } catch (java.lang.Exception e3) {
                        android.util.Log.e("loadData()", "Exception-2 : " + e3);
                        return null;
                    }
                }
            } catch (java.lang.Throwable th) {
                th = th;
                try {
                    fileInputStream.close();
                    throw th;
                } catch (java.lang.Exception e4) {
                    android.util.Log.e("loadData()", "Exception-2 : " + e4);
                    return null;
                }
            }
        } catch (java.lang.Exception e5) {
            e = e5;
            fileInputStream = null;
        } catch (java.lang.Throwable th2) {
            th = th2;
            fileInputStream = null;
            fileInputStream.close();
            throw th;
        }
    }

    public static void loadEffectSound(int i) {
        m_anEffectSoundID[i] = m_cEffectPlayer.a(i);
    }

    /* JADX WARN: Multi-variable type inference failed */
    /* JADX WARN: Type inference failed for: r2v6, types: [java.lang.String] */
    /* JADX WARN: Type inference failed for: r2v9, types: [java.lang.String] */
    private static android.graphics.Bitmap makeBitmapImage(java.lang.String str) {
        java.io.InputStream inputStream;
        java.lang.Throwable th;
        java.io.InputStream inputStream2;
        android.graphics.Bitmap bitmap = null;
        try {
            try {
                inputStream2 = m_cContext.getAssets().open(str);
                try {
                    bitmap = android.graphics.BitmapFactory.decodeStream(inputStream2);
                    try {
                        inputStream2.close();
                        inputStream = inputStream2;
                    } catch (java.io.IOException e) {
                        android.util.Log.e("makeBitmapImage()", "IOException : " + e);
                        inputStream = "makeBitmapImage()";
                    }
                } catch (java.lang.Exception e2) {
                    e = e2;
                    android.util.Log.e("makeBitmapImage()", "Exception : " + e);
                    try {
                        inputStream2.close();
                        inputStream = inputStream2;
                    } catch (java.io.IOException e3) {
                        android.util.Log.e("makeBitmapImage()", "IOException : " + e3);
                        inputStream = "makeBitmapImage()";
                    }
                    return bitmap;
                }
            } catch (java.lang.Throwable th2) {
                th = th2;
                try {
                    inputStream.close();
                } catch (java.io.IOException e4) {
                    android.util.Log.e("makeBitmapImage()", "IOException : " + e4);
                }
                throw th;
            }
        } catch (java.lang.Exception e5) {
            e = e5;
            inputStream2 = null;
        } catch (java.lang.Throwable th3) {
            inputStream = null;
            th = th3;
            inputStream.close();
            throw th;
        }
        return bitmap;
    }

    public static native void ndkResumeStatus();

    public static void pauseGame() {
        m_bCheckPlayingBGM = isPlayingBGM();
        if (m_bCheckPlayingBGM) {
            stopBGMSound();
        }
    }

    public static void playEffectSound(int i) {
        if (m_anEffectSoundID[i] < 0) {
            return;
        }
        m_cEffectPlayer.b(m_anEffectSoundID[i]);
    }

    public static boolean putSharedPreference(java.lang.String str, int i) {
        android.content.SharedPreferences.Editor edit = m_cContext.getSharedPreferences(m_cMainActivity.getPackageName(), 0).edit();
        edit.putLong("shareFlag", i);
        edit.commit();
        return true;
    }

    public static void releaseBGMResource() {
        m_cBGMPlayer.b();
    }

    public static boolean removeData(java.lang.String str) {
        return m_cContext.deleteFile(str);
    }

    public static void requestPurchaseItem(java.lang.String str, int i) {
        m_cMainActivity.a(str);
    }

    public static void resumeGame() {
        if (m_bCheckPlayingBGM) {
            m_bCheckPlayingBGM = false;
            ndkResumeStatus();
            releaseBGMResource();
            loadBGMResource(m_cBGMPlayer.a());
            startBGMSound(true);
        }
    }

    /* JADX WARN: Multi-variable type inference failed */
    /* JADX WARN: Type inference failed for: r2v2, types: [java.lang.String] */
    /* JADX WARN: Type inference failed for: r2v7, types: [java.lang.String] */
    public static boolean saveData(java.lang.String str, byte[] bArr, int i) {
        boolean z = false;
        java.io.FileOutputStream fileOutputStream = null;
        fileOutputStream = null;
        try {
            try {
                fileOutputStream = m_cContext.openFileOutput(str, 0);
                fileOutputStream.write(bArr, 0, i);
                try {
                    fileOutputStream.close();
                    z = true;
                    fileOutputStream = fileOutputStream;
                } catch (java.lang.Exception e) {
                    android.util.Log.e("saveData()", "Exception-2 : " + e);
                    fileOutputStream = "saveData()";
                }
            } catch (java.lang.Throwable th) {
                try {
                    fileOutputStream.close();
                    throw th;
                } catch (java.lang.Exception e2) {
                    android.util.Log.e("saveData()", "Exception-2 : " + e2);
                }
            }
        } catch (java.lang.Exception e3) {
            android.util.Log.e("saveData()", "Exception-1 : " + e3);
            try {
                fileOutputStream.close();
                fileOutputStream = fileOutputStream;
            } catch (java.lang.Exception e4) {
                android.util.Log.e("saveData()", "Exception-2 : " + e4);
                fileOutputStream = "saveData()";
            }
        }
        return z;
    }

    public static void setSecurityKey(java.lang.String str) {
        m_szSecurityKey = str;
    }

    public static void startBGMSound(boolean z) {
        m_cBGMPlayer.a(z);
    }

    public static void startVibrator(int i) {
        m_cVib.vibrate(i);
    }

    public static void stopAllEffectSound() {
        for (int i = 0; i < 32; i++) {
            if (m_anEffectSoundID[i] >= 0) {
                m_cEffectPlayer.c(m_anEffectSoundID[i]);
            }
        }
    }

    public static void stopBGMSound() {
        m_cBGMPlayer.d();
    }

    public static void stopEffectSound(int i) {
        if (m_anEffectSoundID[i] < 0) {
            return;
        }
        m_cEffectPlayer.c(m_anEffectSoundID[i]);
    }

    public static void stopVibrator() {
        m_cVib.cancel();
    }

    public void exitGame() {
        stopBGMSound();
        ndkCloseSocket();
        m_cMainActivity.moveTaskToBack(true);
        m_cMainActivity.finish();
        android.os.Process.killProcess(android.os.Process.myPid());
    }

    public native void nativeStart(int i, int i2);

    public native void ndkCloseSocket();

    public native void ndkKeyPress(int i);

    public native void ndkKeyRelease(int i);

    public native void ndkKeyRepeat(int i);

    public native void ndkOpenGLDraw();

    public native void ndkOpenGLInit(java.lang.String str, boolean z);

    public native void ndkResultPurchaseInt(int i);

    public native void ndkResultPurchaseStr(byte[] bArr);

    public native void ndkSurfaceChanged(int i, int i2);

    public native void ndkTouchDrag(int i, int i2, int i3);

    public native void ndkTouchPress(int i, int i2, int i3);

    public native void ndkTouchRelease(int i, int i2, int i3);
}
