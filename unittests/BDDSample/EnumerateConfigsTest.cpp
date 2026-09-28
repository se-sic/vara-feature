#include "EnumerateConfigs.h"
#include "oxidd/bdd.hpp"
#include "gtest/gtest.h"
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

    TEST(EnumerateConfigsTest, FalseTerminalEmpty) {
        auto Manager = makeMgr(3);
        auto Res = bdd::sample::EnumerateConfigs(Manager, Manager.f());
        EXPECT_TRUE(Res.empty());
    }

    TEST(EnumerateConfigsTest, TrueTerminalFull) {
        auto Manager = makeMgr(3);
        auto Res = bdd::sample::EnumerateConfigs(Manager, Manager.t());
        EXPECT_EQ(Res.size(), 8U);
    }

    TEST(EnumerateConfigsTest, SingleVarHalf) {
        auto Manager = makeMgr(2);
        auto Bdd = Manager.var(0);
        auto Res = bdd::sample::EnumerateConfigs(Manager, Bdd);
        EXPECT_EQ(Res.size(), 2U);
        for(const auto &Config: Res) {
            EXPECT_TRUE(Config[0]);
        }
    }

    TEST(EnumerateConfigsTest, ConjunctionTrue) {
        auto Manager = makeMgr(2);
        auto Bdd = Manager.var(0) & Manager.var(1);
        auto Res = bdd::sample::EnumerateConfigs(Manager, Bdd);
        EXPECT_EQ(Res.size(), 1U);
        EXPECT_TRUE(Res[0][0]);
        EXPECT_TRUE(Res[0][1]);
    }

    TEST(EnumerateConfigsTest, SkippedVar) {
        auto Manager = makeMgr(3);
        auto Bdd = Manager.var(0) & Manager.var(2);
        auto Res = bdd::sample::EnumerateConfigs(Manager, Bdd);
        EXPECT_EQ(Res.size(), 2U);
        for(const auto &Config: Res) {
            EXPECT_TRUE(Config[0]);
            EXPECT_TRUE(Config[2]);
        }
    }

    TEST(EnumerateConfigs, DisjunctionFalse) {
        auto Manager = makeMgr(3);
        auto Bdd = ~Manager.var(0) | ~Manager.var(1) | ~Manager.var(2);
        auto Res = bdd::sample::EnumerateConfigs(Manager, Bdd);
        EXPECT_EQ(Res.size(), 7U);
        for (const auto &Config: Res) {
            EXPECT_FALSE(Config[0] && Config[1] && Config[2]);
        } 
    }
} // namespace bdd::sample
