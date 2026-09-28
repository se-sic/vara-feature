#include "ParseFM.h"

#include "gtest/gtest.h"
#include <cstddef>

namespace bdd::sample {

    TEST(ParseFMTest, MissingFile) {
        auto Fm = bdd::sample::ParseXML("non/existent/file.xml");
        EXPECT_EQ(Fm, nullptr);
    }

    TEST(ParseFMTest, ValidFile) {
        const std::string Path = std::string(BDD_TEST_SOURCE_DIR) + "/Random_Sampler/examples/Polly.xml";
        auto Fm = bdd::sample::ParseXML(Path);
        ASSERT_NE(Fm, nullptr);
        EXPECT_GT(Fm->size(), 0U);
    }

} // namespace bdd::sample