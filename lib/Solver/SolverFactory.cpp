#include "vara/Solver/SolverFactory.h"
#include "vara/Feature/Feature.h"
#include "vara/Feature/FeatureModel.h"
#include "vara/Feature/FeatureTreeNode.h"
#include "vara/Solver/Solver.h"
#include "vara/Solver/Z3Solver.h"
#include <algorithm>
#include <memory>
#include <vector>

namespace vara::solver {

std::unique_ptr<Solver> SolverFactory::initializeZ3Solver() {
  std::unique_ptr<Z3Solver> S = Z3Solver::create();
  return S;
}

std::unique_ptr<Solver>
SolverFactory::applyModelOnSolver(const feature::FeatureModel &Model,
                                  std::unique_ptr<Solver> S) {
  // Check which feature is in an alternative group and save it for 'addFeature'
  std::vector<string> V;
  for (const auto &R : Model.relationships()) {
    for (const auto &Child : R->children()) {
      const auto *ChildFeature = (const feature::Feature *)Child;
      V.insert(V.begin(), ChildFeature->getName().str());
    }
  }

  // Iterate over all features first
  for (auto *F : Model.features()) {
    S->addFeature(*F,
                  std::find(V.begin(), V.end(), F->getName().str()) != V.end());
  }

  // Iterate over all constraints
  for (const auto &C : Model.booleanConstraints()) {
    S->addConstraint(*C->constraint());
  }
  for (const auto &C : Model.nonBooleanConstraints()) {
    S->addConstraint(*C->constraint());
  }
  for (const auto &C : Model.mixedConstraints()) {
    S->addMixedConstraint(*C->constraint(), C->exprKind(), C->req());
  }

  // Iterate over all relationships
  for (const auto &R : Model.relationships()) {
    S->addRelationship(*R);
  }
  return S;
}

} // namespace vara::solver
