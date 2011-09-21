#if defined(WIN32)
#  pragma warning(disable:4819)
#endif
#include <math.h>

/*
** line() を使ってベジェ曲線を描く
*/

/* (x, y) に色 c で点を打つ関数 (他で定義している) */
extern void point(int, int, const double *);

/* 線分を描く */
void line(int x0, int y0, int x1, int y1, const double *c)
{
  /*
  ** 以前作成した線分を描く関数 line() の中身をここに書く
  */
}

/* ベジェ曲線の分割数 */
#define STEP 20

/* p0～p3 を制御点とするベジェ曲線の折れ線近似を色 c で描く */
void bezier(const double *p0, const double *p1,
	    const double *p2, const double *p3,
	    const double *c)
{
  /*
  ** (1) ここに line() を使って４点 p0, p1, p2, p3 を制御点とする
  **     ベジェ曲線の折れ線近似を色 c で描くプログラムを書く
  */
}

/*
** 制御点データ
*/
static double curve1[][2] = {
  {  0.0, -0.6 },
  {  0.8, -0.2 },
  {  0.8,  0.8 },
  {  0.0,  0.4 },
};

static double curve2[][2] = {
  {  0.0, -0.6 },
  { -0.8, -0.2 },
  { -0.8,  0.8 },
  {  0.0,  0.4 },
};

/*
** 図形の描画
*/
void draw(int width, int height)
{
  static int frame = 0;
  double point1[4][2], color1[] = { 1.0, 0.3, 0.1 };
  double point2[4][2], color2[] = { 0.1, 0.3, 1.0 };
  double cx = (double)width * 0.5;
  double cy = (double)height * 0.5;
  double s = sin(((frame++) & 0x7ff) * 0.00153473) + 0.2;
  double sx = cx * s, sy = cy * s;
  int i;

  /* ウィンドウの大きさに合わせてスケーリング */
  for (i = 0; i < 4; i++) {
    point1[i][0] = curve1[i][0] * sx + cx;
    point1[i][1] = curve1[i][1] * sy + cy;
    point2[i][0] = curve2[i][0] * sx + cx;
    point2[i][1] = curve2[i][1] * sy + cy;
  }
  
  bezier(point1[0], point1[1], point1[2], point1[3], color1);
  bezier(point2[0], point2[1], point2[2], point2[3], color2);
}
