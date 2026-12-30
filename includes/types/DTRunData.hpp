#pragma once

using namespace geode::prelude;

struct DTNewRunData {
  int startUnits;
  int endUnits;
  int deaths;
};

template <>
struct matjson::Serialize<DTNewRunData> {
  static Result<DTNewRunData> fromJson(const Value& value) {
    DTNewRunData data;
    data.startUnits = value["startUnits"].asInt().unwrapOr(-1);
    data.endUnits = value["endUnits"].asInt().unwrapOr(-1);
    data.deaths = value["deaths"].asInt().unwrapOr(0);
    return Ok(data);
  }
};
