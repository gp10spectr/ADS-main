// Copyright 2026 Khaferl Pavel

#include <gtest/gtest.h>
#include <stdexcept>
#include "lib_dsu/dsu.h"

TEST(DSUConstructor, InitialSize) {
    DSU dsu(9);
    EXPECT_EQ(dsu.get_size(), 9u);
}

TEST(DSUConstructor, EveryElementIsOwnRoot) {
    DSU dsu(9);
    for (size_t i = 1; i <= 9; ++i) {
        EXPECT_EQ(dsu.find(i), i);
    }
}

TEST(DSUConstructor, ZeroSize) {
    DSU dsu(0);
    EXPECT_EQ(dsu.get_size(), 0u);
}

TEST(DSUFind, ZeroThrows) {
    DSU dsu(5);
    EXPECT_THROW(dsu.find(0), std::out_of_range);
}

TEST(DSUFind, BeyondSizeThrows) {
    DSU dsu(5);
    EXPECT_THROW(dsu.find(6), std::out_of_range);
    EXPECT_THROW(dsu.find(100), std::out_of_range);
}

TEST(DSUFind, BoundaryValuesOk) {
    DSU dsu(5);
    EXPECT_NO_THROW(dsu.find(1));
    EXPECT_NO_THROW(dsu.find(5));
}

TEST(DSUUnion, ConnectsTwoElements) {
    DSU dsu(9);
    dsu.uni(1, 5);
    EXPECT_EQ(dsu.find(1), dsu.find(5));
}

TEST(DSUUnion, DifferentSetsRemainSeparate) {
    DSU dsu(9);
    dsu.uni(1, 5);
    EXPECT_NE(dsu.find(1), dsu.find(2));
    EXPECT_NE(dsu.find(1), dsu.find(3));
    EXPECT_NE(dsu.find(1), dsu.find(4));
    EXPECT_NE(dsu.find(5), dsu.find(6));
}

TEST(DSUUnion, Idempotent) {
    DSU dsu(9);
    dsu.uni(1, 5);
    size_t r = dsu.find(1);
    dsu.uni(1, 5);
    dsu.uni(5, 1);
    EXPECT_EQ(dsu.find(1), r);
    EXPECT_EQ(dsu.find(5), r);
}

TEST(DSUUnion, SelfUnionNoOp) {
    DSU dsu(9);
    dsu.uni(3, 3);
    EXPECT_EQ(dsu.find(3), 3u);
    EXPECT_NE(dsu.find(3), dsu.find(4));
}

TEST(DSUUnion, Transitivity) {
    DSU dsu(9);
    dsu.uni(1, 5);
    dsu.uni(5, 2);
    EXPECT_EQ(dsu.find(1), dsu.find(2));
    EXPECT_EQ(dsu.find(1), dsu.find(5));
}

TEST(DSUUnion, OrderDoesNotMatterForConnectivity) {
    DSU a(9), b(9);
    a.uni(1, 5); a.uni(3, 6); a.uni(2, 6); a.uni(5, 2);
    b.uni(2, 5); b.uni(6, 3); b.uni(6, 2); b.uni(5, 1);
    for (size_t i = 1; i <= 9; ++i)
        for (size_t j = 1; j <= 9; ++j)
            EXPECT_EQ(a.find(i) == a.find(j),
                      b.find(i) == b.find(j));
}

TEST(DSUAssignment, FullTrace) {
    DSU dsu(9);
    dsu.uni(1, 5);
    dsu.uni(3, 6);
    dsu.uni(2, 6);
    dsu.uni(5, 2);

    size_t root = dsu.find(1);
    EXPECT_EQ(dsu.find(2), root);
    EXPECT_EQ(dsu.find(3), root);
    EXPECT_EQ(dsu.find(5), root);
    EXPECT_EQ(dsu.find(6), root);

    EXPECT_NE(dsu.find(4), root);
    EXPECT_NE(dsu.find(7), root);
    EXPECT_NE(dsu.find(8), root);
    EXPECT_NE(dsu.find(9), root);
    EXPECT_EQ(dsu.find(4), 4u);
    EXPECT_EQ(dsu.find(7), 7u);
    EXPECT_EQ(dsu.find(8), 8u);
    EXPECT_EQ(dsu.find(9), 9u);
}

TEST(DSUPathCompression, RepeatedFindIsStable) {
    DSU dsu(9);
    dsu.uni(1, 5);
    dsu.uni(5, 2);
    size_t r = dsu.find(2);
    for (int i = 0; i < 1000; ++i) {
        EXPECT_EQ(dsu.find(2), r);
        EXPECT_EQ(dsu.find(5), r);
        EXPECT_EQ(dsu.find(1), r);
    }
}

TEST(DSUStress, LongChainAllConnected) {
    const size_t N = 10000;
    DSU dsu(N);
    for (size_t i = 1; i < N; ++i)
        dsu.uni(i, i + 1);

    size_t root = dsu.find(1);
    for (size_t i = 1; i <= N; ++i)
        EXPECT_EQ(dsu.find(i), root);
}

TEST(DSUStress, ManySwarms) {
    const size_t K = 10;
    const size_t G = 1000;
    DSU dsu(K * G);
    for (size_t g = 0; g < G; ++g)
        for (size_t i = 1; i < K; ++i)
            dsu.uni(g * K + 1, g * K + i + 1);

    for (size_t g = 0; g < G; ++g) {
        size_t r = dsu.find(g * K + 1);
        for (size_t i = 0; i < K; ++i)
            EXPECT_EQ(dsu.find(g * K + i + 1), r);
        if (g > 0)
            EXPECT_NE(dsu.find(g * K + 1), dsu.find((g - 1) * K + 1));
    }
}