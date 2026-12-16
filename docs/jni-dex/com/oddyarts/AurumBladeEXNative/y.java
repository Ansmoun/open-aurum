package com.oddyarts.AurumBladeEXNative;

/* loaded from: /workspace/github__Ansmoun__open-aurum/extracted/classes.dex */
class y implements android.view.View.OnTouchListener {
    final /* synthetic */ com.oddyarts.AurumBladeEXNative.x a;

    y(com.oddyarts.AurumBladeEXNative.x xVar) {
        this.a = xVar;
    }

    /* JADX WARN: Can't fix incorrect switch cases order, some code will duplicate */
    @Override // android.view.View.OnTouchListener
    public boolean onTouch(android.view.View view, android.view.MotionEvent motionEvent) {
        if (!this.a.b.h()) {
            int action = motionEvent.getAction() & android.support.v4.view.ag.b;
            int actionIndex = motionEvent.getActionIndex();
            switch (action) {
                case 0:
                    this.a.c = motionEvent.getPointerId(0);
                    this.a.a.a(0, (int) motionEvent.getX(actionIndex), (int) motionEvent.getY(actionIndex));
                    break;
                case 1:
                    this.a.a.b(this.a.c != motionEvent.getPointerId(actionIndex) ? 1 : 0, (int) motionEvent.getX(actionIndex), (int) motionEvent.getY(actionIndex));
                    break;
                case 2:
                    for (int i = 0; i < motionEvent.getPointerCount() && i <= 1; i++) {
                        this.a.a.c(this.a.c != motionEvent.getPointerId(i) ? 1 : 0, (int) motionEvent.getX(i), (int) motionEvent.getY(i));
                    }
                case 5:
                    if (motionEvent.getPointerCount() <= 2) {
                        this.a.a.a(this.a.c != motionEvent.getPointerId(actionIndex) ? 1 : 0, (int) motionEvent.getX(actionIndex), (int) motionEvent.getY(actionIndex));
                        break;
                    }
                    break;
                case 6:
                    if (motionEvent.getPointerCount() <= 2) {
                        this.a.a.b(this.a.c != motionEvent.getPointerId(actionIndex) ? 1 : 0, (int) motionEvent.getX(actionIndex), (int) motionEvent.getY(actionIndex));
                        break;
                    }
                    break;
            }
        }
        return true;
    }
}
