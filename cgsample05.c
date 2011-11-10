#include <math.h>
#include <stdio.h>

/* (x, y) に色 c で点を打つ関数 (他で定義している) */
extern void point(int, int, const double *);

/* 線分を描く */
void line(int x0, int y0, int x1, int y1, const double *c)
{
  /*
  ** (1) 以前作成した線分を描く関数 line() の中身をここに書く
  */
  int x, y, ix, iy, a, ax, ay, b, bx, by, d, dx, dy, e;
  
  ix = iy = 1;
  
  if ((dx = x1 - (x = x0)) < 0) {
    dx = -dx;
    ix = -ix;
  }
  
  if ((dy = y1 - (y = y0)) < 0) {
    dy = -dy;
    iy = -iy;
  }
  
  if (dx < dy) {
    a = -(dx + dx);
    b = (d = dy) + dy;
    ay = iy;
    bx = ix;
    ax = by = 0;
  }
  else {
    a = -(dy + dy);
    b = (d = dx) + dx;
    ax = ix;
    by = iy;
    ay = bx = 0;
  }    
  
  for (e = d;;) {
    point(x, y, c);
    if (--d < 0) break;
    x += ax;
    y += ay;
    if ((e += a) <= 0) {
      x += bx;
      y += by;
      e += b;
    }
  }
}

/* p0, p1, p2, p3 を制御点とする曲線上の t における点の位置を p に求める */
static void p(const double *p0, const double *p1,
  const double *p2, const double *p3,
  double t, double *p)
{
  double t1 = 1.0 - t;                 /* 1 - t */
  double t2 = t * t;                   /* t の２乗 */
  double t3 = t2 * t;                  /* t の３乗 */
  double t12 = t1 * t1;                /* (1 - t) の２乗 */
  double t13 = t12 * t1;               /* (1 - t) の３乗 */
  double t12t = t12 * t * 3.0;         /* (1 - t) の２乗 × t × 3 */
  double t1t2 = t1 * t2 * 3.0;         /* (1 - t) × t の２乗 × 3 */

  p[0] = p0[0] * t13 + p1[0] * t12t + p2[0] * t1t2 + p3[0] * t3;
  p[1] = p0[1] * t13 + p1[1] * t12t + p2[1] * t1t2 + p3[1] * t3;
}

/* p0, p1, p2, p3 を制御点とする曲線の区間 [ta, tb] を描く */
static const void curve(const double *p0, const double *p1,
  const double *p2, const double *p3,
  double ta, double tb, const double *c)
{
  static const double SMOOTH = 1.0;
  double tc;
  double pa[2], pb[2], pc[2];
  double d, v[2], l;

  tc = (ta + tb) * 0.5;

  p(p0, p1, p2, p3, ta, pa);
  p(p0, p1, p2, p3, tb, pb);
  p(p0, p1, p2, p3, tc, pc);

  v[0] = pb[0] - pa[0];
  v[1] = pb[1] - pa[1];
  l = sqrt(v[0] * v[0] + v[1] * v[1]);
	d = fabs(v[1] * pc[0] - v[0] * pc[1] - v[1] * pa[0] + v[0] * pa[1]);

  if (d <= SMOOTH * l) {
    line((int)pa[0], (int)pa[1], (int)pb[0], (int)pb[1], c);
  }
  else {
    curve(p0, p1, p2, p3, ta, tc, c);
    curve(p0, p1, p2, p3, tc, tb, c);
  }
}

/* p0～p3 を制御点とするベジェ曲線の折れ線近似を色 c で描く */
void bezier(const double *p0, const double *p1,
  const double *p2, const double *p3, const double *c)
{
  static const int STEP = 20; /* ベジェ曲線の分割数 */
  /*
  ** (2) ここに line() を使って４点 p0, p1, p2, p3 を制御点とする
  **     ベジェ曲線の折れ線近似を色 c で描くプログラムを書く
  */
  curve(p0, p1, p2, p3, 0.0, 0.5, c);
  curve(p0, p1, p2, p3, 0.5, 1.0, c);
}

/* bezier() を使って図形を描く */
void draw(int width, int height)
{
  /*
  ** (3) 以下を bezier() を使って自分で考えた図形を描くプログラムに書き換える
  **     引数 width と height は開いたウィンドウの幅と高さの画素数
  */

  /* ウィンドウの中心位置 */
  double cx = (double)width * 0.5;
  double cy = (double)height * 0.5;

  /* 制御点データ */
  const double p[2][4][2] =
  {
    {
      {  0.0 * cx + cx, -0.6 * cy + cy },
      {  0.8 * cx + cx, -0.2 * cy + cy },
      {  0.8 * cx + cx,  0.8 * cy + cy },
      {  0.0 * cx + cx,  0.4 * cy + cy },
    },
    {
      {  0.0 * cx + cx, -0.6 * cy + cy },
      { -0.8 * cx + cx, -0.2 * cy + cy },
      { -0.8 * cx + cx,  0.8 * cy + cy },
      {  0.0 * cx + cx,  0.4 * cy + cy },
    },
  };
  
  /* 色データ */
  static const double c[2][3] =
  {
    { 1.0, 0.3, 0.1 },
    { 0.1, 0.3, 1.0 },
  };
  
  int i;
  
  for (i = 0; i < 2; ++i) {
    bezier(p[i][0], p[i][1], p[i][2], p[i][3], c[i]);
  }
  /* ここまでを書き換える */
}
