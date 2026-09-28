#include "EnumerateInteractions.h"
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

    TEST(EnumerateInteractionsTest, T1TwoVarsValid) {
        auto Manager = makeMgr(2);
        std::vector<std::vector<bool>> ValidConfigs = {{false, false}, {false, true}, {true, false}, {true, true}};
        auto Res = bdd::sample::EnumerateInteractions(Manager, 1, ValidConfigs);
        EXPECT_EQ(Res.size(), 4U);
    }

    TEST(EnumerateInteractionsTest, T2TwoVarsValid) {
        auto Manager = makeMgr(2);
        std::vector<std::vector<bool>> ValidConfigs = {{false, false}, {false, true}, {true, false}, {true, true}};
        auto Res = bdd::sample::EnumerateInteractions(Manager, 2, ValidConfigs);
        EXPECT_EQ(Res.size(), 4U);
    }

    TEST(EnumerateInteractionsTest, T3ThreeVarsValid) {
        auto Manager = makeMgr(3);
        std::vector<std::vector<bool>> ValidConfigs = {{false, false, false}, {false, true, false}, {true, false, false}, {false, false, true}, {true, true, false}, {true, false, true}, {false, true, true}, {true, true, true}};
        auto Res = bdd::sample::EnumerateInteractions(Manager, 3, ValidConfigs);
        EXPECT_EQ(Res.size(), 8U);
    }

    TEST(EnumerateInteractionsTest, T1ThreeVarsConfig) {
        auto Manager = makeMgr(3);
        std::vector<std::vector<bool>> ValidConfigs = {{true, false, true}};
        auto Res = bdd::sample::EnumerateInteractions(Manager, 1, ValidConfigs);
        EXPECT_EQ(Res.size(), 3U);
    }

    TEST(EnumerateInteractionsTest, T1NoValidConfig) {
        auto Manager = makeMgr(2);
        std::vector<std::vector<bool>> ValidConfigs = {};
        auto Res = bdd::sample::EnumerateInteractions(Manager, 1, ValidConfigs);
        EXPECT_EQ(Res.size(), 0U);
    }

    TEST(EnumerateInteractionsTest, T2ThreeVarsConfig) {
        auto Manager = makeMgr(3);
        std::vector<std::vector<bool>> ValidConfigs = {{true, false, true}};
        auto Res = bdd::sample::EnumerateInteractions(Manager, 2, ValidConfigs);
        EXPECT_EQ(Res.size(), 3U);
    }

} // namespace bdd::sample