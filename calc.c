#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <limits.h>

/*
円の方程式
x^2 + y^2 = r^2
y = (+-)sqrt(r^2 - x^2)

円の方程式の微分
dy/dx = (-+)x/sqrt(r^2 - x^2)

一次方程式
y = ax + b
b = y - ax
*/

typedef struct s_set {
  double x;
  double y;
  double gosa;
} t_set;

int main() {
  // 地球一周 40,000,000 m
  double R = 40000000/(M_PI * 2);
  double STEP = 100000000;
  double HEIGHT = R + 6; // 6 m の高さから観測する

  t_set smallest;
  smallest.x = INFINITY;
  smallest.y = INFINITY;
  smallest.gosa = INFINITY;
  
  for (int i = 0; i < STEP; ++i) {
      // 円上の座標を一つずつ取る
      double circle_x = i * R / STEP;
      double circle_y = sqrt(pow(R, 2) - pow(circle_x, 2));
      // 各点での傾き
      double katamuki = -circle_x / circle_y;
      // その一次関数の切片
      double b = circle_y - katamuki * circle_x;
      // HEIGHT との誤差が最小になればいい
      double fabs_tmp = fabs(b - HEIGHT);
      // printf("[debug]: %f, %f, %f, %f, %f\n", circle_x, circle_y, katamuki, b, fabs_tmp);
      if (fabs_tmp < smallest.gosa) {
        smallest.x = circle_x;
        smallest.y = circle_y;
	smallest.gosa = fabs_tmp;
      }      
  }
  printf("円上の点: x: %.10f, y: %.10f, HEIGHT と切片の誤差: %.10f\n",
         smallest.x, smallest.y, smallest.gosa);
  double result_distance =
      sqrt(pow(smallest.x, 2) + pow(HEIGHT - smallest.y, 2));
  printf("地平線までの距離: %f km", result_distance / 1000);
  return 0;
}
