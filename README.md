# MultiSave-3DS

A Nintendo 3DS homebrew project aiming to provide three named save slots with
"Save as..." and "Load from..." workflows.

## Current status

**Prototype V1:** initial 3DS application shell, three-slot selection UI, and
GitHub Actions build workflow. Save/load actions are not connected to a save
backend yet. This build does not read, write, copy, or replace game save data.

## Important technical note

A normal homebrew application cannot safely access arbitrary installed games'
private save archives simply through the standard filesystem API. A generic
save manager needs a carefully designed privileged access layer and per-title
compatibility checks. MultiSave will not overwrite a game's active save until
backup, verification, restore, and failure-recovery behavior have been tested.

MultiSave itself will have one installed title ID. It will not duplicate a
game's title ID.

## Build

GitHub Actions builds the \`.3dsx\` using the \`devkitpro/devkitarm\` container.
Run it from **Actions → Build MultiSave-3DS**, or push a commit to \`main\`.

## Prototype controls

- Left / Right: select one of the three slots
- A: placeholder for "Save as..."
- Y: placeholder for "Load from..."
- START: exit

## Roadmap

- [x] Initial application shell and three-slot menu
- [x] GitHub Actions build workflow
- [ ] Define a safe save-backend interface
- [ ] Implement verified backup and restore operations
- [ ] Add slot names, metadata, and overwrite confirmation
- [ ] Test with supported titles before claiming compatibility
