#include "EnumerateInteractions.h"
#include "InteractionCoverage.h"
#include "TWiseSampler.h"
#include "gtest/gtest.h"
#include <algorithm>
#include <vector>

namespace bdd::sample {

    TEST(TWiseSamplerTest, CoversAllInts) {
        std::vector<std::vector<bool>> ValidConfigs = {{false, false}, {false, true}, {true, false}, {true, true}};
        std::vector<bdd::sample::Interaction> Ints = {
            {.Variables{0},  .Values{false}}, {.Variables{0}, .Values{true}}, {.Variables{1}, .Values{false}}, {.Variables{1}, .Values{true}}
        };
        auto Res = bdd::sample::TSample(ValidConfigs, Ints);

        for(const auto &I: Ints) {
            bool Covered = false;
            for(const auto &C: Res) {
                if(bdd::sample::CoverageCheck(C, I)) {
                    Covered = true;
                    break;
                }
            }

            EXPECT_TRUE(Covered);
        }

    }

    TEST(TWiseSamplerTest, CheckForSubset) {
        std::vector<std::vector<bool>> ValidConfigs = {{false, false}, {false, true}, {true, false}, {true, true}};
        std::vector<bdd::sample::Interaction> Ints = {
            {.Variables{0},  .Values{true}}, {.Variables{1}, .Values{true}}
        };
        auto Res = bdd::sample::TSample(ValidConfigs, Ints);
        
        for(const auto &Conf: Res){
            bool ContainsSample = std::ranges::find(ValidConfigs, Conf) != ValidConfigs.end();
            
            EXPECT_TRUE(ContainsSample);
        }
    }

    TEST(TWiseSamplerTest, EmptyInts) {
        std::vector<std::vector<bool>> ValidConfigs = {{false, false},{true, true}};
        std::vector<Interaction> Ints = {};
        auto Res = bdd::sample::TSample(ValidConfigs, Ints);

        EXPECT_TRUE(Res.empty());
    }

    TEST(TWiseSamplerTest, SingleConfigCoversAllInts) {
        std::vector<std::vector<bool>> ValidConfigs = {{true, false, true}};
        std::vector<Interaction> Ints = {
            {.Variables{0}, .Values{true}}, {.Variables{1}, .Values{false}}, {.Variables{2}, .Values{true}}
        };
        auto Res = bdd::sample::TSample(ValidConfigs, Ints);

        EXPECT_EQ(Res.size(), 1U);
        EXPECT_EQ(Res[0], (std::vector<bool>{true, false, true}));
    }

    TEST(TWiseSamplerTest, NoValidInts) {
        std::vector<std::vector<bool>> ValidConfigs = {{true, false, true}};
        std::vector<Interaction> Ints = {
            {.Variables{0}, .Values{false}}, {.Variables{1}, .Values{true}}, {.Variables{2}, .Values{false}}
        };
        auto Res = bdd::sample::TSample(ValidConfigs, Ints);

        EXPECT_TRUE(Res.empty());
    }

} // namespace bdd::sample