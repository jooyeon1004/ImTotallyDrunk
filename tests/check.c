#define _CRT_SECURE_NO_WARNINGS
#include <assert.h>
#include <stdio.h>
#include "../player.h"
#include "../ranking.h"

static void jump_tests(void) {
    Player p;
    Player_Init(&p);
    assert(p.x == 5 && p.y == 24 && !p.isJumping && p.drunk_gauge == 0);
    p.drunk_gauge = 79;
    Player_Jump(&p);
    Player_Update(&p);
    assert(p.y == 21 && p.isJumping);
    float v = p.velocity_y;
    Player_Jump(&p);
    assert(p.velocity_y == v);
    for (int i = 0; i < 20; ++i) Player_Update(&p);
    assert(!p.isJumping && p.y == 24);

    p.drunk_gauge = 80;
    for (int i = 0; i < 10; ++i) Player_Update(&p);
    assert(p.y == 10 && !p.isJumping);
    Player_Jump(&p);
    Player_Update(&p);
    assert(p.isJumping && p.y == 13);
    for (int i = 0; i < 25; ++i) Player_Update(&p);
    assert(p.y == 10 && !p.isJumping);
    p.drunk_gauge -= 30;
    for (int i = 0; i < 7; ++i) Player_Update(&p);
    assert(p.y == 24 && !p.isJumping);
    puts("PASS: jump, blocked double jump, inverted jump, recovery");
}

static void ranking_tests(void) {
    const int expected[4][TOP_N] = {
        {3118, 2278, 1613, 1578, 1368}, {1824, 1004, 637, 430, 242},
        {1721, 1278, 1144, 894, 748}, {1212, 887, 490, 459, 305}
    };
    FILE *fp = fopen("samples/rank.txt", "r");
    int scores[TOP_N];
    assert(fp);
    for (int d = 0; d < 4; ++d) {
        rewind(fp);
        assert(ReadTopScores(fp, d, scores) == TOP_N);
        for (int i = 0; i < TOP_N; ++i) assert(scores[i] == expected[d][i]);
    }
    fclose(fp);
    puts("PASS: sample top five for all four modes");

    fp = fopen("build/rank-test.tmp", "w+");
    assert(fp);
    for (int i = 0; i < 110; ++i) fprintf(fp, "%d 0\n", i);
    fputs("not a score\n5000 0 extra\n1111 2\n-1 0\n9999999999999999999999 0\n109 0\n500 0", fp);
    rewind(fp);
    assert(ReadTopScores(fp, 0, scores) == 5);
    assert(scores[0] == 500 && scores[1] == 109 && scores[2] == 109);
    assert(scores[3] == 108 && scores[4] == 107);
    rewind(fp);
    assert(ReadTopScores(fp, 1, scores) == 0);
    fclose(fp);
    remove("build/rank-test.tmp");
    puts("PASS: >100 scores, ties, invalid rows and empty mode");
}

int main(void) {
    jump_tests();
    ranking_tests();
    return 0;
}
