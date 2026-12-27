#ifndef RANKING_H
#define RANKING_H
#include <stdio.h>

#define TOP_N 5
// 현재 모드의 점수를 내림차순으로 반환한다. 동점도 별개의 기록이다.
int ReadTopScores(FILE *fp, int difficulty, int scores[TOP_N]);

#endif
