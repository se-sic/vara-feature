#include "BDDSampler.h"
#include "Probabilities.h"
#include "oxidd/bdd.hpp"

#include <gtest/gtest.h>
#include <cstdint>
#include <map>
#include <utility>
#include <vector>

namespace bdd::sample {

    static oxidd::bdd_manager makeMgr(std::size_t VarCount) {             //NOLINT Function 'makeMgr' declared 'static', move to anonymous namespace instead
        static constexpr size_t InnerNodeCapacity = 1024L * 1024 * 64;
        static constexpr size_t CacheCapacity = 1024L * 1024 * 16;
        static constexpr uint32_t ThreadCount = 8;
        std::map<oxidd::bdd_function, std::pair<double, double>> SatMap;
        oxidd::bdd_manager Manager = oxidd::bdd_manager(InnerNodeCapacity, CacheCapacity, ThreadCount);

        std::vector<std::string> Names;
        Names.reserve(VarCount);

        for(std::size_t I = 0; I < VarCount; ++I) {
            Names.push_back("Var" + std::to_string(I));
        }

        std::vector<const char*> NamesCstr;
        NamesCstr.reserve(Names.size());

        for (const auto & Name: Names) { 
            NamesCstr.push_back(Name.c_str());
        }

        auto Res = Manager.add_named_vars(std::span<const char*>(NamesCstr));
        return Manager;
    }

    TEST(BDDSamplerTest, TerminalOnly) {
        auto Manager = makeMgr(2);
        std::map<oxidd::bdd_function, std::pair<double, double>> SatMap;
        auto Sample = generateConfiguration(Manager, Manager.t(), &SatMap);
        EXPECT_TRUE(Sample.empty());
    }

    TEST(BDDSamplerTest, SampleValidConfigs) {
        auto Manager = makeMgr(2);
        auto Bdd = Manager.var(0) & Manager.var(1);
        std::map<oxidd::bdd_function, std::pair<double, double>> SatMap;
        bdd::sample::getPr(Manager, Bdd, &SatMap);

        bdd::sample::SeedRng(42);
        auto Sample = generateConfiguration(Manager, Bdd, &SatMap);

        EXPECT_EQ(Sample.size(), 2U);
        EXPECT_TRUE(Sample[0]);
        EXPECT_TRUE(Sample[1]);
    }

    TEST(BDDSamplerTest, SameSeedSameSample) {
        auto Manager = makeMgr(2);
        auto Bdd = Manager.var(0) | Manager.var(1);
        std::map<oxidd::bdd_function, std::pair<double, double>> SatMap;
        bdd::sample::getPr(Manager, Bdd, &SatMap);

        bdd::sample::SeedRng(42);
        auto SampleA = generateConfiguration(Manager, Bdd, &SatMap);
        bdd::sample::SeedRng(42);
        auto SampleB = generateConfiguration(Manager, Bdd, &SatMap);

        EXPECT_EQ(SampleA, SampleB);
    }

} // namespace bdd::sample