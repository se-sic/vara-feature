#include "vara/Configuration/Configuration.h"

#include "gtest/gtest.h"

namespace vara::feature {
TEST(ConfigurationOption, basicAccessors) {
  const ConfigurationOption FalseOption("foo", "false");
  EXPECT_EQ("foo", FalseOption.name());
  EXPECT_TRUE(FalseOption.isBool());
  EXPECT_FALSE(FalseOption.isInt());
  EXPECT_FALSE(FalseOption.isString());
  EXPECT_EQ(FalseOption.boolValue(), false);
  EXPECT_EQ("false", FalseOption.asString());
  EXPECT_EQ("foo: false", FalseOption.toString());

  const ConfigurationOption Option("foo", "true");
  EXPECT_EQ("foo", Option.name());
  EXPECT_TRUE(Option.isBool());
  EXPECT_FALSE(Option.isInt());
  EXPECT_FALSE(Option.isString());
  EXPECT_EQ(Option.boolValue(), true);
  EXPECT_EQ("true", Option.asString());
  EXPECT_EQ("foo: true", Option.toString());

  const ConfigurationOption Option2("baz", "1");
  EXPECT_EQ("baz", Option2.name());
  EXPECT_TRUE(Option2.isInt());
  EXPECT_FALSE(Option2.isString());
  EXPECT_FALSE(Option2.isBool());
  EXPECT_EQ(1, Option2.intValue());
  EXPECT_EQ("1", Option2.asString());
  EXPECT_EQ("baz: 1", Option2.toString());

  const ConfigurationOption UnparseableOption("foobar", "test");
  EXPECT_EQ("foobar", UnparseableOption.name());
  EXPECT_TRUE(UnparseableOption.isString());
  EXPECT_FALSE(UnparseableOption.isBool());
  EXPECT_FALSE(UnparseableOption.isInt());
  EXPECT_EQ("test", UnparseableOption.stringValue());
  EXPECT_EQ("test", UnparseableOption.asString());
  EXPECT_EQ("foobar: test", UnparseableOption.toString());
}

TEST(ConfigurationOption, negativeTests) {
  const ConfigurationOption TrueOption("o", "false");
  EXPECT_FALSE(TrueOption.stringValue().has_value());
  EXPECT_FALSE(TrueOption.intValue().has_value());
  EXPECT_EQ(TrueOption.boolValue(), false);

  const ConfigurationOption IntOption("p", "42");
  EXPECT_EQ(42, IntOption.intValue());
  EXPECT_FALSE(IntOption.stringValue().has_value());
  EXPECT_FALSE(IntOption.boolValue().has_value());

  const ConfigurationOption StringOption("q", "test");
  EXPECT_EQ("test", StringOption.stringValue());
  EXPECT_FALSE(StringOption.intValue().has_value());
  EXPECT_FALSE(StringOption.boolValue().has_value());
}
} // namespace vara::feature
