#include "asp/fs/fs.hpp"
#include "handlers/DataMigrationHandler.hpp"
#include "handlers/LogHandler.hpp"
#include "handlers/SaveHandler.hpp"
#include "handlers/settings/Settings.hpp"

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
  LogHandler::init();

  Settings::init();
  Settings::addListeners();

  DataMigrationHandler::migrateAll();
}
