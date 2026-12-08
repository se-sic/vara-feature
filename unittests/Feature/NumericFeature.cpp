#include "vara/Feature/Feature.h"
#include "vara/Feature/FeatureModelBuilder.h"

#include "llvm/Support/Casting.h"

#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include <cstdint>
#include <iterator>
#include <variant>
#include <vector>

namespace vara::feature {
TEST(NumericFeature, NumericFeatureBasics) {
  const NumericFeature A("A", NumericFeature::ValueRangeType(0, 1), true);

  EXPECT_EQ("A", A.getName());
  EXPECT_TRUE(A.isOptional());
  EXPECT_FALSE(A.getParent());
}

TEST(NumericFeature, isa) {
  const NumericFeature A("A", NumericFeature::ValueRangeType(0, 1));

  EXPECT_TRUE(llvm::isa<NumericFeature>(A));
  EXPECT_FALSE(llvm::isa<BinaryFeature>(A));
  EXPECT_FALSE(llvm::isa<RootFeature>(A));
}

TEST(NumericFeature, NumericFeaturePair) {
  const NumericFeature A("A", NumericFeature::ValueRangeType(0, 1));

  ASSERT_TRUE(
      (std::holds_alternative<NumericFeature::ValueRangeType>(A.getValues())));
  EXPECT_EQ((std::get<NumericFeature::ValueRangeType>(A.getValues())).first, 0);
  EXPECT_EQ((std::get<NumericFeature::ValueRangeType>(A.getValues())).second,
            1);
}

TEST(NumericFeature, NumericFeatureVector) {
  const NumericFeature A("A", std::vector<int64_t>{0, 1, 2, 3});

  ASSERT_TRUE(
      std::holds_alternative<NumericFeature::ValueListType>(A.getValues()));
  EXPECT_THAT(std::get<NumericFeature::ValueListType>(A.getValues()),
              testing::ElementsAre(0, 1, 2, 3));
}

TEST(NumericFeature, NumericFeatureRoot) {
  auto B = FeatureModelBuilder();

  B.makeFeature<NumericFeature>("F", NumericFeature::ValueRangeType(0, 1));
  B.makeRoot("F");

  EXPECT_FALSE(B.buildFeatureModel());
}

TEST(NumericFeature, NumericFeatureChildren) {
  FeatureModelBuilder B;
  B.makeFeature<NumericFeature>("a", NumericFeature::ValueRangeType(0, 1));
  B.addEdge("a", "aa")->makeFeature<BinaryFeature>("aa");
  auto FM = B.buildFeatureModel();
  ASSERT_TRUE(FM);

  EXPECT_EQ(
      std::distance(FM->getFeature("a")->begin(), FM->getFeature("a")->end()),
      1);
  if (auto *F = llvm::dyn_cast<Feature>(*FM->getFeature("a")->begin())) {
    EXPECT_EQ("aa", F->getName());
  } else {
    FAIL();
  }
}

} // namespace vara::feature
