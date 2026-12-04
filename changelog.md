# Changelog

## 1.2.0-beta.1

- Add UI for viewing saved level data.
- Add button to open the UI to level screens: level info, editor level info, pause menu, main level select. 
  Can enable/disable in settings. UI is required to use the linking feature.
- Some code reorganization for UI stuff.
- Move the best percentage label to below progress bar.

Note: Possibly no more level linking, a bit too much hassle.

## 1.1.8

- Add extra percentage features:
  - Golden new best for vanilla percentage.
  - Current best percentage label now have decimal (value is saved & loaded).
  - Add setting option for decimal pause menu percentages (both new & legacy progress).
  - Add option for percentage symbol in label.
- Reduce current best label update frequency.
- Improve guard for platformer levels.
- Fix persistent label font is not updated properly (add settings option for this).
- Fix custom settings button not working.
- Remove noclip check (was not working at all), might attempt cheat detection again in a future version.

## 1.1.7

- Add extra feature: golden new best percentage.
- Fix file extension checking (me missing a big red box in migration docs).

## 1.1.6

- Fix incorrectly updating run counter data.

## 1.1.5

- Update to Geode v6.1.0 and GD 2.2091.
- Add persistent label (check settings).
- Add percentage symbol in label (check settings).

## 1.1.4

- Block saving & loading for platformer levels.
- Add extra file for level name (for later or when you want to manually edit data).
- Fix new best label is smaller than normal.
- Extra feature: show current best in percentage label.

## 1.1.3

- Separate label into run & count part. Count part is smaller for clarity. 

## 1.1.2

- Bump Geode to 5.10.1.
- Add setting to configure label popup style (3 styles).
- Minor code changes.

## 1.1.1

- Rework how the mod get percentage.
- A minor fix to run start percentage.

## 1.1.0

- Add decimal precision support for label:
  - The label can be integer (`34x8`, `56-100x2`...), or decimal (`34.1x4`, `56.99-100.00x2`).
  - The run count is grouped, `1-3`'s count includes both `1.2-3.4` and `1.56-3-99`.
  - The label precision level can be changed in setting,
    and the save data will always keep track of the most precise variant.
  - This update also <cr>changed the save data format</cr>, the mod will update the data, but if it fails,
    try the migrate button in the mod setting.
- Add setting to configure label opacity.
- Percentage in label will be properly clamped to 0-100,
  any run that isn't completion but have progress bar already at 100 will be clamped to 99.999 (similar to vanilla).
- Fix saving on exit even if no level was loaded.

## 1.0.3

- Improve label for percentages between 0 and 1 (decimals).
- Update description & README.

## 1.0.2

- Add explicit checks for JSON key.

## 1.0.1

- Add some guards to file reading & parsing.

## 1.0.0

- Initial version.
