package com.miguelduval.mpcmk2groovebox;

import android.content.Context;
import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.Paint;
import android.graphics.RectF;
import android.view.MotionEvent;
import android.widget.SeekBar;

/** Rotary level control. SeekBar supplies the standard accessible adjustable range. */
final class MpcMetronomeLevelView extends SeekBar {
    private final Paint paint = new Paint(Paint.ANTI_ALIAS_FLAG);
    private final RectF arc = new RectF();
    private float downX, downY;
    private int downProgress;

    MpcMetronomeLevelView(Context context) {
        super(context);
        setMax(100);
        setFocusable(true);
        setContentDescription("Metronome level");
    }

    @Override protected synchronized void onDraw(Canvas canvas) {
        final float cx = getWidth() / 2f, cy = getHeight() / 2f;
        final float radius = Math.max(1f, Math.min(cx, cy) * 0.74f);
        final float stroke = radius * 0.18f;
        arc.set(cx-radius, cy-radius, cx+radius, cy+radius);
        paint.setStyle(Paint.Style.FILL);
        paint.setColor(Color.rgb(17, 18, 21));
        canvas.drawCircle(cx, cy, radius * 1.10f, paint);
        paint.setStyle(Paint.Style.STROKE);
        paint.setStrokeWidth(stroke);
        paint.setStrokeCap(Paint.Cap.ROUND);
        paint.setColor(Color.rgb(65, 66, 72));
        canvas.drawArc(arc, 135f, 270f, false, paint);
        paint.setColor(Color.rgb(205, 20, 72));
        canvas.drawArc(arc, 135f, 270f * getProgress() / getMax(), false, paint);
        paint.setStyle(Paint.Style.FILL);
        paint.setColor(Color.rgb(39, 40, 45));
        canvas.drawCircle(cx, cy, radius * 0.76f, paint);
        final double angle = Math.toRadians(135.0 + 270.0 * getProgress() / getMax());
        paint.setColor(Color.rgb(220, 222, 226));
        canvas.drawCircle(cx + (float)Math.cos(angle)*radius*0.57f,
                cy + (float)Math.sin(angle)*radius*0.57f, stroke*0.25f, paint);
    }

    @Override public boolean onTouchEvent(MotionEvent event) {
        if (!isEnabled()) return false;
        switch (event.getActionMasked()) {
            case MotionEvent.ACTION_DOWN:
                downX = event.getX();
                downY = event.getY();
                downProgress = getProgress();
                if (getParent() != null) getParent().requestDisallowInterceptTouchEvent(true);
                setPressed(true);
                return true;
            case MotionEvent.ACTION_MOVE:
                final float span = Math.max(1f, Math.min(getWidth(), getHeight()));
                final int next = Math.max(0, Math.min(getMax(), downProgress
                        + Math.round((downY - event.getY() + event.getX() - downX)
                        * getMax() / span)));
                setProgress(next);
                invalidate();
                return true;
            case MotionEvent.ACTION_UP:
            case MotionEvent.ACTION_CANCEL:
                setPressed(false);
                if (getParent() != null) getParent().requestDisallowInterceptTouchEvent(false);
                if (event.getActionMasked() == MotionEvent.ACTION_UP) performClick();
                return true;
            default:
                return true;
        }
    }

    @Override public boolean performClick() {
        super.performClick();
        return true;
    }
}
