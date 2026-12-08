#include "vara/Feature/OrderedFeatureVector.h"
#include "vara/Feature/Feature.h"

#include <algorithm>

namespace vara::feature::deprecated {

void OrderedFeatureVector::insert(Feature *F) {
  Features.insert(std::ranges::upper_bound(
                      Features, F,
                      [](vara::feature::Feature *A, vara::feature::Feature *B) {
                        return *A < *B;
                      }),
                  F);
}

} // namespace vara::feature::deprecated
