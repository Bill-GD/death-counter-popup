#include "asp/fs/fs.hpp"
#include "handlers/DataMigrationHandler.hpp"
#include "handlers/LogHandler.hpp"
#include "handlers/SaveHandler.hpp"
#include "handlers/settings/Settings.hpp"
#include "utils/LevelUtils.hpp"

using namespace geode::prelude;

$execute {
  (void)asp::fs::createDirAll(SaveHandler::PATH / "backups");
}

$on_game(Exiting) {
  if (SaveHandler::isLevelSet()) {
    SaveHandler::saveData();
  }
}

$on_mod(Loaded) {
  Settings::init();
  Settings::addListeners();

  LogHandler::init();

  // const auto dataSourceValue = LevelUtils::isModLoaded("elohmrow.death_tracker")
  //                                ? MERGE_DATA_SOURCE_MOD.data()
  //                                : MERGE_DATA_SOURCE_VANILLA.data();
  // Settings::setMergeDataSource(dataSourceValue);
  // Mod::get()->setSettingValue<std::string>("merge-data-source", dataSourceValue);

  DataMigrationHandler::migrateAll();
}

$on_game(ModsLoaded) {
  if (!LevelUtils::isModLoaded("elohmrow.death_tracker") && Settings::getMergeDataSource() == MERGE_DATA_SOURCE_MOD) {
    Notification::create(
      "Death Tracker mod not loaded, update settings to use vanilla",
      NotificationIcon::Warning
    )->show();
  }
}
