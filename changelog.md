# Changelog

## 1.2.0-beta.3 (01/01/2027)

- Add support for new Death Tracker data format.
- Add support for vanilla tracker data.
- Add setting option to change base data source: Death Tracker mod or vanilla Tracker.
- Add play button to popup, skips & notifies for incomplete dailies & weeklies (locked by demon keys).
- Add level run stats to level info in data viewer.
- Add decimal best to more menus.
- Add log & debug overlay.
- Update mod description.

## 1.2.0-beta.2 (06/12/2026)

- Fix run sorting in level data popup.
- Fix internal parsing code.
- Fix some data not saved properly when loading level for the 1st time.
- Fix crash caused when other mods open levels their way(s).
- Fix data not saved when opening levels from Carousel Lists mod (or mods with similar level exit flow).

## 1.2.0-beta.1 (05/12/2026)

- Add UI for viewing saved level data.
- Add button to open the UI to level screens: level info, editor level info, pause menu, main level select.
  Can enable/disable in settings.
- Some code reorganization for UI stuff.
- Move the best percentage label to below progress bar.

Note: Possibly no more level linking, a bit too much hassle.

## 1.1.8 (03/12/2026)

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

## 1.1.7 (30/11/2026)

- Add extra feature: golden new best percentage.
- Fix file extension checking (me missing a big red box in migration docs).

## 1.1.6 (29/11/2026)

- Fix incorrectly updating run counter data.

## 1.1.5 (29/11/2026)

- Update to Geode v6.1.0 and GD 2.2091.
- Add persistent label (check settings).
- Add percentage symbol in label (check settings).

## 1.1.4 (19/09/2026)

- Block saving & loading for platformer levels.
- Add extra file for level name (for later or when you want to manually edit data).
- Fix new best label is smaller than normal.
- Extra feature: show current best in percentage label.

## 1.1.3 (15/09/2026)

- Separate label into run & count part. Count part is smaller for clarity.

## 1.1.2 (12/09/2026)

- Bump Geode to 5.10.1.
- Add setting to configure label popup style (3 styles).
- Minor code changes.

## 1.1.1 (14/08/2026)

- Rework how the mod get percentage.
- A minor fix to run start percentage.

## 1.1.0 (13/08/2026)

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

## 1.0.3 (15/07/2026)

- Improve label for percentages between 0 and 1 (decimals).
- Update description & README.

## 1.0.2 (03/07/2026)

- Add explicit checks for JSON key.

## 1.0.1 (02/07/2026)

- Add some guards to file reading & parsing.

## 1.0.0 (30/06/2026)

- Initial version.
