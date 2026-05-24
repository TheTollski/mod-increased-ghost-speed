# mod-increased-ghost-speed

Increases player movement speed while released as a ghost without changing normal living player speed.

## Configuration

Copy `conf/increased_ghost_speed.conf.dist` to your worldserver module config directory as `increased_ghost_speed.conf`, then adjust:

```ini
IncreasedGhostSpeed.Enable = 1
IncreasedGhostSpeed.Rate = 1.5
```

The rate is applied on top of the server's normal ghost and wisp speed auras.

