#include "InteractionCoverage.h"
#include "EnumerateInteractions.h"

#include "gtest/gtest.h"

namespace bdd::sample {

    TEST(CoverageCheckTest, SingleVarMatch) {
        std::vector<bool> Config = {true, false, false};
        Interaction I{.Variables={0}, .Values={true}};
        EXPECT_TRUE(bdd::sample::CoverageCheck(Config, I));
    }

    TEST(CoverageCheckTest, SingleVarMismatch) {
        std::vector<bool> Config = {true, false, false};
        Interaction I{.Variables={2}, .Values={true}};
        EXPECT_FALSE(bdd::sample::CoverageCheck(Config, I));
    }

    TEST(CoverageCheckTest, MultiVarAllMatch) {
        std::vector<bool> Config = {true, false, true, false};
        Interaction I{.Variables={0, 2}, .Values={true, true}};
        EXPECT_TRUE(bdd::sample::CoverageCheck(Config, I));
    }

    TEST(CoverageCheckTest, MultiVarOneMismatch) {
        std::vector<bool> Config = {true, false, true, false};
        Interaction I{.Variables={0, 1}, .Values={true, true}};
        EXPECT_FALSE(bdd::sample::CoverageCheck(Config, I));
    }

    TEST(CoverageCheckTest, EmptyInteraction) {
        std::vector<bool> Config = {true, false, true, false};
        Interaction I{.Variables={}, .Values={}};
        EXPECT_TRUE(bdd::sample::CoverageCheck(Config, I));
    }

    TEST(CoverageCheckTest, AllVarMismatch) {
        std::vector<bool> Config = {true, false, true, false};
        Interaction I{.Variables={0, 1, 2, 3}, .Values={false, true, false, true}};
        EXPECT_FALSE(bdd::sample::CoverageCheck(Config, I));
    }

} // namespace bdd::sample