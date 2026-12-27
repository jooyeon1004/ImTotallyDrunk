// GitHub 공개본에서 분리한 순위표 로직
#include "ranking.h"
#include <limits.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <errno.h>

int ReadTopScores(FILE *fp, int difficulty, int scores[TOP_N]) {
    char line[128];
    int count = 0;
    if (!fp || !scores || difficulty < 0 || difficulty > 3) return 0;
    while (fgets(line, sizeof line, fp)) {
        if (!strchr(line, '\n') && !feof(fp)) {
            int ch;
            while ((ch = fgetc(fp)) != EOF && ch != '\n') {}
            continue;
        }
        char *end;
        errno = 0;
        long value = strtol(line, &end, 10);
        if (end == line || errno || value < 0 || value > INT_MAX ||
            !isspace((unsigned char)*end)) continue;
        while (isspace((unsigned char)*end)) ++end;
        if (*end != '0' + difficulty) continue;
        ++end;
        while (isspace((unsigned char)*end)) ++end;
        if (*end) continue;

        // 한 줄을 읽을 때마다 상위 다섯 자리만 유지한다.
        int pos = count;
        while (pos > 0 && scores[pos - 1] < value) {
            if (pos < TOP_N) scores[pos] = scores[pos - 1];
            --pos;
        }
        if (pos < TOP_N) scores[pos] = (int)value;
        if (count < TOP_N) ++count;
    }
    return count;
}
