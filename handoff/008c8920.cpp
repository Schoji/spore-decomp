// 0x008c8920 Make2ndDegreeEdgeList, best version (f6). Target: src/game/UTFSpore_Win32/t2ksc.cpp, in place of its "// @ 0x008c8920" region.
// Flags: /O2 /MD /Gy /TP /arch:SSE /fp:fast
// ALSO NEEDED: drawParabola in the same file as it stands now (static __declspec(noinline), parameters P0 = last, P1 = control, P2 = next; already matched and recorded).
// Goto-free: the walk must stay an irreducible flow graph (retail's contour loop is not rotated); that is what the switch with a case label inside the line loop is for.
// @ 0x008c8920
static __forceinline void Walk_Make2ndDegreeEdgeList(tsiScanConv* sc, long* x, long* y, char* onCurve, long start, long end)
{
    long last = start;
    long cur;
    long x0, y0;
    long ctrlX, ctrlY;

    if (onCurve[start]) {
        x0 = x[start];
        y0 = y[start];
        ctrlX = ctrlY = 0;
        cur = -1;
        if ((x0 & 0x3f) == 0x20) {
            sc->prevX0 = x[end];
            if (!onCurve[end]) {
                x[start] = --x0;
            } else if (sc->prevX0 == x0) {
                if (end != start && onCurve[end - 1])
                sc->prevX0 = x[end - 1];
                if (sc->prevX0 == x0)
                x[start] = --x0;
            }
        }
        if ((y0 & 0x3f) == 0x20) {
            sc->prevY0 = y[end];
            if (!onCurve[end]) {
                y[start] = --y0;
            } else if (sc->prevY0 == y0) {
                if (end != start && onCurve[end - 1])
                sc->prevY0 = y[end - 1];
                if (sc->prevY0 == y0)
                y[start] = --y0;
            }
        }
    } else {
        ctrlX = x[start];
        ctrlY = y[start];
        x0 = x[end];
        y0 = y[end];
        if (!onCurve[end]) {
            x0 = (ctrlX + x0 + 1) >> 1;
            y0 = (ctrlY + y0 + 1) >> 1;
            if ((x0 & 0x3f) == 0x20) {
                x0--;
                x[start]--;
                x[end]--;
            }
            if ((y0 & 0x3f) == 0x20) {
                y0--;
                y[start]--;
                y[end]--;
            }
        } else {
            if ((x0 & 0x3f) == 0x20)
            x[end] = --x0;
            if ((y0 & 0x3f) == 0x20)
            y[end] = --y0;
        }
        cur = start;
        last = end;
    }
    for (;;) {
        switch (cur >= 0) {
            default:
            for (;;) {
                long next = cur + 1;
                if (next > end)
                next = start;
                const long nextX = x[next];
                const long nextY = y[next];
                if (!onCurve[next]) {
                    const long midX = (nextX + ctrlX + 1) >> 1;
                    const long midY = (ctrlY + nextY + 1) >> 1;
                    drawParabola(sc, x0, y0, ctrlX, ctrlY, midX, midY);
                    if (next == start)
                    return;
                    x0 = midX;
                    y0 = midY;
                    ctrlX = nextX;
                    ctrlY = nextY;
                    last = cur;
                    cur = next;
                } else {
                    drawParabola(sc, x0, y0, ctrlX, ctrlY, nextX, nextY);
                    if (next == start) return;
                    last = next; x0 = nextX; y0 = nextY;
                    break; }
                if (cur < 0) break; }
            for (;;) {
                cur = -1;
                case false:
                {                cur = last + 1;
                    if (cur > end)
                    cur = start;
                    ctrlX = x[cur];
                    ctrlY = y[cur];
                    if (!onCurve[cur]) { if (cur == start) return; break; }
                    drawLine(sc, x0, y0, ctrlX, ctrlY);
                    if (cur == start) return;
                    last = cur; x0 = ctrlX; y0 = ctrlY;
            }}
        }
    }
}
void Make2ndDegreeEdgeList(tsiScanConv* sc)
{
    long* const x = sc->x;
    long* const y = sc->y;
    char* const onCurve = sc->onCurve;

    for (long contour = 0; contour < sc->numberOfContours; contour++) {
        const long start = sc->startPoint[contour];
        const long end = sc->endPoint[contour];
        Walk_Make2ndDegreeEdgeList(sc, x, y, onCurve, start, end);
    }
}
