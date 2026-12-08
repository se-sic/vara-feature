#include "vara/Sampling/SampleSetParser.h"

#include "stats.hpp"
#include "vara/Configuration/Configuration.h"
#include "vara/Feature/FeatureModel.h"
#include "llvm/ADT/StringRef.h"
#include <algorithm>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace vara::sampling {

std::vector<std::unique_ptr<vara::feature::Configuration>>
SampleSetParser::readConfigurations(const feature::FeatureModel &Model,
                                    llvm::StringRef CsvPath) {
  csv::CSVFormat Format;
  Format.delimiter(';');
  auto V = std::vector<std::unique_ptr<vara::feature::Configuration>>();
  csv::CSVReader Reader(CsvPath, Format);
  for (const csv::CSVRow &Row : Reader) {
    auto Config = std::make_unique<vara::feature::Configuration>();
    auto ColumnNames = Row.get_col_names();
    for (auto *F : Model.features()) {
      if (std::find(ColumnNames.begin(), ColumnNames.end(), F->getName()) !=
          ColumnNames.end()) {
        if (auto Kind = F->getKind();
            Kind == feature::Feature::FeatureKind::FK_BINARY ||
            Kind == feature::Feature::FeatureKind::FK_ROOT) {
          if (std::string(Row[F->getName().str()].get()) == "0") {
            Config->setConfigurationOption(F->getName(), "false");
          } else {
            Config->setConfigurationOption(F->getName(), "true");
          }
        } else {
          Config->setConfigurationOption(
              F->getName(), llvm::StringRef(Row[F->getName().str()].get()));
        }
      }
    }
    V.insert(V.begin(), std::move(Config));
  }
  return V;
}
} // namespace vara::sampling
