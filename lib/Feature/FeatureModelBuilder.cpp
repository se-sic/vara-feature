#include "vara/Feature/FeatureModelBuilder.h"
#include "vara/Feature/FeatureModel.h"
#include "vara/Utils/Result.h"
#include "llvm/Support/raw_ostream.h"

#include <cassert>
#include <memory>
#include <utility>

namespace vara::feature {

//===----------------------------------------------------------------------===//
//                        FeatureModelBuilder
//===----------------------------------------------------------------------===//

std::unique_ptr<FeatureModel> FeatureModelBuilder::buildFeatureModel() {
  assert(FM->getRoot() && "FeatureModel has no root.");

  if (const Result E = FeatureBuilder.commit(); !E) {
    llvm::errs() << "Building features failed with error: " << E << '\n';
    ModelBuilder.abort();
    RelationBuilder.abort();
    return nullptr;
  }

  if (const Result E = ModelBuilder.commit(); !E) {
    llvm::errs() << "Building feature tree failed with error: " << E << '\n';
    RelationBuilder.abort();
    return nullptr;
  }

  if (const Result E = RelationBuilder.commit(); !E) {
    llvm::errs() << "Building feature relations failed with error: " << E
                 << '\n';
    return nullptr;
  }

  return std::move(FM);
}

} // namespace vara::feature
