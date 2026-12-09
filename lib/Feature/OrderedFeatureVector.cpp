#include "vara/Feature/OrderedFeatureVector.h"
#include "vara/Feature/Feature.h"

#include <algorithm> // IWYU pragma: keep

namespace vara::feature::deprecated {

void OrderedFeatureVector::insert(Feature *F) {
  // clang-tidy 19 does not map std::ranges::upper_bound to <algorithm>.
  // NOLINTNEXTLINE(misc-include-cleaner)
  Features.insert(std::ranges::upper_bound(
                      Features, F,
                      [](vara::feature::Feature *A, vara::feature::Feature *B) {
                        return *A < *B;
                      }),
                  F);
}

} // namespace vara::feature::deprecated
