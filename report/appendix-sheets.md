# Appendix A — complete results per order and profile

One sheet per order and profile; columns as defined in §5 of the report. dev rows are measured by the tutorials, ESI rows are reference values (`≈0`: at or below the round-off floor of §5.4; `–`: no ratio defined). The sheets are the output of `python3 scripts/summary.py --sheets tutorials/<case>...`.

### Nested Cartesian pair (60², 120²)

#### hex60→hex120, linear

| method | one map L1 | one map Linf | one round trip L1 | one round trip Linf | 250 trips L1 | 250 trips Linf | gain L1 | gain Linf | growth | conservation drift | overshoot % |
|---|---|---|---|---|---|---|---|---|---|---|---|
| dev intersection | 1.25e-2 | 2.08e-2 | ≈0 | ≈0 | ≈0 | ≈0 | – | – | – | 1.46e-16 | 0 |
| dev nearest | 1.25e-2 | 2.08e-2 | ≈0 | ≈0 | ≈0 | ≈0 | – | – | – | 0 | 0 |
| ESI corrected, zeroGradient walls | 3.43e-4 | 1.04e-2 | ≈0 | ≈0 | ≈0 | ≈0 | – | – | – | 4.38e-16 | 0 |
| ESI corrected, calculated walls | ≈0 | ≈0 | ≈0 | ≈0 | ≈0 | ≈0 | – | – | – | 2.92e-16 | 0 |
| ESI limited, zeroGradient walls | 3.46e-4 | 2.08e-2 | ≈0 | ≈0 | ≈0 | ≈0 | – | – | – | 4.38e-16 | 0 |
| ESI limited, calculated walls | ≈0 | ≈0 | ≈0 | ≈0 | ≈0 | ≈0 | – | – | – | 2.92e-16 | 0 |

#### hex60→hex120, narrow hill

| method | one map L1 | one map Linf | one round trip L1 | one round trip Linf | 250 trips L1 | 250 trips Linf | gain L1 | gain Linf | growth | conservation drift | overshoot % |
|---|---|---|---|---|---|---|---|---|---|---|---|
| dev intersection | 4.12e-3 | 2.66e-2 | ≈0 | ≈0 | ≈0 | ≈0 | – | – | – | 1.89e-16 | 0 |
| dev nearest | 4.12e-3 | 2.66e-2 | ≈0 | ≈0 | ≈0 | ≈0 | – | – | – | 0 | 0 |
| ESI corrected, zeroGradient walls | 8.11e-5 | 5.91e-4 | ≈0 | ≈0 | ≈0 | ≈0 | – | – | – | 1.01e-13 | 0.059 |
| ESI corrected, calculated walls | 8.11e-5 | 5.91e-4 | ≈0 | ≈0 | ≈0 | ≈0 | – | – | – | 1.01e-13 | 0.059 |
| ESI limited, zeroGradient walls | 7.78e-5 | 2.79e-3 | ≈0 | ≈0 | ≈0 | ≈0 | – | – | – | 9.99e-14 | 0 |
| ESI limited, calculated walls | 7.78e-5 | 2.79e-3 | ≈0 | ≈0 | ≈0 | ≈0 | – | – | – | 9.99e-14 | 0 |

#### hex60→hex120, wide hill

| method | one map L1 | one map Linf | one round trip L1 | one round trip Linf | 250 trips L1 | 250 trips Linf | gain L1 | gain Linf | growth | conservation drift | overshoot % |
|---|---|---|---|---|---|---|---|---|---|---|---|
| dev intersection | 1.33e-2 | 2.63e-2 | ≈0 | ≈0 | ≈0 | ≈0 | – | – | – | 3.68e-16 | 0 |
| dev nearest | 1.33e-2 | 2.63e-2 | ≈0 | ≈0 | ≈0 | ≈0 | – | – | – | 0 | 0 |
| ESI corrected, zeroGradient walls | 3.83e-4 | 7.38e-3 | ≈0 | ≈0 | ≈0 | ≈0 | – | – | – | 2.78e-14 | 0 |
| ESI corrected, calculated walls | 8.66e-5 | 3.90e-4 | ≈0 | ≈0 | ≈0 | ≈0 | – | – | – | 2.87e-14 | 0 |
| ESI limited, zeroGradient walls | 4.41e-4 | 1.43e-2 | ≈0 | ≈0 | ≈0 | ≈0 | – | – | – | 2.78e-14 | 0 |
| ESI limited, calculated walls | 8.83e-5 | 1.37e-3 | ≈0 | ≈0 | ≈0 | ≈0 | – | – | – | 2.86e-14 | 0 |

#### hex60→hex120, disc

| method | one map L1 | one map Linf | one round trip L1 | one round trip Linf | 250 trips L1 | 250 trips Linf | gain L1 | gain Linf | growth | conservation drift | overshoot % |
|---|---|---|---|---|---|---|---|---|---|---|---|
| dev intersection | 7.24e-3 | 5.92e-1 | ≈0 | ≈0 | ≈0 | ≈0 | – | – | – | 1.53e-16 | 0 |
| dev nearest | 7.24e-3 | 5.92e-1 | ≈0 | ≈0 | ≈0 | ≈0 | – | – | – | 1.53e-16 | 0 |
| ESI corrected, zeroGradient walls | 7.57e-3 | 3.55e-1 | ≈0 | ≈0 | ≈0 | ≈0 | – | – | – | 8.84e-14 | 14.8 |
| ESI corrected, calculated walls | 7.57e-3 | 3.55e-1 | ≈0 | ≈0 | ≈0 | ≈0 | – | – | – | 8.84e-14 | 14.8 |
| ESI limited, zeroGradient walls | 4.56e-3 | 3.55e-1 | ≈0 | ≈0 | ≈0 | ≈0 | – | – | – | 4.49e-14 | ≈0 |
| ESI limited, calculated walls | 4.56e-3 | 3.55e-1 | ≈0 | ≈0 | ≈0 | ≈0 | – | – | – | 4.51e-14 | 1e-10 |

#### hex120→hex60, linear

| method | one map L1 | one map Linf | one round trip L1 | one round trip Linf | 250 trips L1 | 250 trips Linf | gain L1 | gain Linf | growth | conservation drift | overshoot % |
|---|---|---|---|---|---|---|---|---|---|---|---|
| dev intersection | ≈0 | ≈0 | 1.25e-2 | 2.08e-2 | 1.25e-2 | 2.08e-2 | 1 | 1 | 1 | 2.92e-16 | 0 |
| dev nearest | 1.30e-2 | 2.08e-2 | 1.69e-2 | 4.17e-2 | 1.69e-2 | 4.17e-2 | 0.738 | 0.5 | 1 | 9.55e-5 | 0 |
| ESI corrected, zeroGradient walls | ≈0 | ≈0 | 3.43e-4 | 1.04e-2 | 3.43e-4 | 1.04e-2 | 36.5 | 2 | 1 | 4.38e-16 | 0 |
| ESI corrected, calculated walls | ≈0 | ≈0 | ≈0 | ≈0 | ≈0 | ≈0 | – | – | – | 2.92e-16 | 0 |
| ESI limited, zeroGradient walls | ≈0 | ≈0 | 3.46e-4 | 2.08e-2 | 3.46e-4 | 2.08e-2 | 36.1 | 1 | 1 | 4.38e-16 | 0 |
| ESI limited, calculated walls | ≈0 | ≈0 | ≈0 | ≈0 | ≈0 | ≈0 | – | – | – | 2.92e-16 | 0 |

#### hex120→hex60, narrow hill

| method | one map L1 | one map Linf | one round trip L1 | one round trip Linf | 250 trips L1 | 250 trips Linf | gain L1 | gain Linf | growth | conservation drift | overshoot % |
|---|---|---|---|---|---|---|---|---|---|---|---|
| dev intersection | 2.19e-10 | 2.73e-8 | 4.12e-3 | 2.66e-2 | 4.12e-3 | 2.66e-2 | 1 | 1 | 1 | 1.89e-16 | 0 |
| dev nearest | 4.31e-3 | 2.66e-2 | 5.07e-3 | 5.28e-2 | 5.07e-3 | 5.28e-2 | 0.813 | 0.504 | 1 | 1.15e-3 | 0 |
| ESI corrected, zeroGradient walls | 2.19e-10 | 2.73e-8 | 8.11e-5 | 5.91e-4 | 8.11e-5 | 5.91e-4 | 50.9 | 45.1 | 1 | 1.01e-13 | 0.059 |
| ESI corrected, calculated walls | 2.19e-10 | 2.73e-8 | 8.11e-5 | 5.91e-4 | 8.11e-5 | 5.91e-4 | 50.9 | 45.1 | 1 | 1.01e-13 | 0.059 |
| ESI limited, zeroGradient walls | 2.19e-10 | 2.73e-8 | 7.78e-5 | 2.79e-3 | 7.78e-5 | 2.79e-3 | 53 | 9.55 | 1 | 9.99e-14 | 0 |
| ESI limited, calculated walls | 2.19e-10 | 2.73e-8 | 7.78e-5 | 2.79e-3 | 7.78e-5 | 2.79e-3 | 53 | 9.55 | 1 | 1.00e-13 | 0 |

#### hex120→hex60, wide hill

| method | one map L1 | one map Linf | one round trip L1 | one round trip Linf | 250 trips L1 | 250 trips Linf | gain L1 | gain Linf | growth | conservation drift | overshoot % |
|---|---|---|---|---|---|---|---|---|---|---|---|
| dev intersection | ≈0 | ≈0 | 1.33e-2 | 2.63e-2 | 1.33e-2 | 2.63e-2 | 1 | 1 | 1 | 1.84e-16 | 0 |
| dev nearest | 1.42e-2 | 2.63e-2 | 1.67e-2 | 5.23e-2 | 1.67e-2 | 5.23e-2 | 0.794 | 0.502 | 1 | 2.16e-4 | 0 |
| ESI corrected, zeroGradient walls | ≈0 | ≈0 | 3.83e-4 | 7.38e-3 | 3.83e-4 | 7.38e-3 | 34.6 | 3.56 | 1 | 2.78e-14 | 0 |
| ESI corrected, calculated walls | ≈0 | ≈0 | 8.66e-5 | 3.90e-4 | 8.66e-5 | 3.90e-4 | 153 | 67.3 | 1 | 2.86e-14 | 0 |
| ESI limited, zeroGradient walls | ≈0 | ≈0 | 4.41e-4 | 1.43e-2 | 4.41e-4 | 1.43e-2 | 30.1 | 1.83 | 1 | 2.78e-14 | 0 |
| ESI limited, calculated walls | ≈0 | ≈0 | 8.83e-5 | 1.37e-3 | 8.83e-5 | 1.37e-3 | 150 | 19.2 | 1 | 2.86e-14 | 0 |

#### hex120→hex60, disc

| method | one map L1 | one map Linf | one round trip L1 | one round trip Linf | 250 trips L1 | 250 trips Linf | gain L1 | gain Linf | growth | conservation drift | overshoot % |
|---|---|---|---|---|---|---|---|---|---|---|---|
| dev intersection | 5.37e-5 | 5.49e-3 | 7.24e-3 | 5.94e-1 | 7.24e-3 | 5.94e-1 | 1 | 1 | 1 | 0 | 0 |
| dev nearest | 7.69e-3 | 5.92e-1 | 8.25e-3 | 1.00 | 8.25e-3 | 1.00 | 0.877 | 0.594 | 1 | 3.89e-3 | 0 |
| ESI corrected, zeroGradient walls | 5.37e-5 | 5.49e-3 | 7.57e-3 | 3.52e-1 | 7.57e-3 | 3.52e-1 | 0.956 | 1.69 | 1 | 8.85e-14 | 14.7 |
| ESI corrected, calculated walls | 5.37e-5 | 5.49e-3 | 7.57e-3 | 3.52e-1 | 7.57e-3 | 3.52e-1 | 0.956 | 1.69 | 1 | 8.85e-14 | 14.7 |
| ESI limited, zeroGradient walls | 5.37e-5 | 5.49e-3 | 4.56e-3 | 3.52e-1 | 4.56e-3 | 3.52e-1 | 1.59 | 1.69 | 1 | 4.51e-14 | ≈0 |
| ESI limited, calculated walls | 5.37e-5 | 5.49e-3 | 4.56e-3 | 3.52e-1 | 4.56e-3 | 3.52e-1 | 1.59 | 1.69 | 1 | 4.52e-14 | 1e-10 |


### Non-nested Cartesian pair (60², 93²)

#### hex60→hex93, linear

| method | one map L1 | one map Linf | one round trip L1 | one round trip Linf | 250 trips L1 | 250 trips Linf | gain L1 | gain Linf | growth | conservation drift | overshoot % |
|---|---|---|---|---|---|---|---|---|---|---|---|
| dev intersection | 5.11e-3 | 1.48e-2 | 4.62e-3 | 1.33e-2 | 1.16e-1 | 4.03e-1 | 1 | 1 | 25 | 1.75e-15 | 0 |
| dev nearest | 1.44e-2 | 4.17e-2 | ≈0 | ≈0 | ≈0 | ≈0 | – | – | – | 1.68e-4 | 0 |
| ESI corrected, zeroGradient walls | 3.12e-4 | 7.39e-3 | 1.58e-4 | 2.44e-3 | 4.30e-3 | 5.82e-2 | 26.9 | 6.92 | 27.2 | 5.55e-15 | 0 |
| ESI corrected, calculated walls | ≈0 | ≈0 | ≈0 | ≈0 | 5.46e-3 | 1.52e-1 | 21.2 | 2.64 | – | 4.82e-15 | 0 |
| ESI limited, zeroGradient walls | 3.16e-4 | 1.48e-2 | 1.60e-4 | 4.63e-3 | 4.33e-3 | 8.06e-2 | 26.7 | 5 | 27 | 5.55e-15 | 0 |
| ESI limited, calculated walls | ≈0 | ≈0 | ≈0 | ≈0 | 5.35e-3 | 1.28e-1 | 21.6 | 3.14 | – | 4.97e-15 | 0 |

#### hex60→hex93, narrow hill

| method | one map L1 | one map Linf | one round trip L1 | one round trip Linf | 250 trips L1 | 250 trips Linf | gain L1 | gain Linf | growth | conservation drift | overshoot % |
|---|---|---|---|---|---|---|---|---|---|---|---|
| dev intersection | 1.63e-3 | 1.68e-2 | 1.47e-3 | 1.53e-2 | 4.49e-2 | 3.73e-1 | 1 | 1 | 30.6 | 3.03e-15 | 0 |
| dev nearest | 4.44e-3 | 4.57e-2 | ≈0 | ≈0 | ≈0 | ≈0 | – | – | – | 3.30e-5 | 0 |
| ESI corrected, zeroGradient walls | 4.92e-5 | 4.29e-4 | 2.73e-5 | 2.14e-4 | 1.13e-3 | 6.40e-3 | 39.8 | 58.2 | 41.3 | 3.24e-14 | 0.3 |
| ESI corrected, calculated walls | 4.92e-5 | 4.29e-4 | 2.73e-5 | 2.14e-4 | 1.13e-3 | 6.40e-3 | 39.8 | 58.2 | 41.3 | 3.24e-14 | 0.3 |
| ESI limited, zeroGradient walls | 5.02e-5 | 3.34e-3 | 2.38e-5 | 1.92e-4 | 6.19e-4 | 1.41e-2 | 72.6 | 26.4 | 26 | 3.20e-14 | 0.014 |
| ESI limited, calculated walls | 5.02e-5 | 3.34e-3 | 2.38e-5 | 1.92e-4 | 6.20e-4 | 1.41e-2 | 72.5 | 26.4 | 26.1 | 3.20e-14 | 0.014 |

#### hex60→hex93, wide hill

| method | one map L1 | one map Linf | one round trip L1 | one round trip Linf | 250 trips L1 | 250 trips Linf | gain L1 | gain Linf | growth | conservation drift | overshoot % |
|---|---|---|---|---|---|---|---|---|---|---|---|
| dev intersection | 5.17e-3 | 1.66e-2 | 4.67e-3 | 1.54e-2 | 1.21e-1 | 5.06e-1 | 1 | 1 | 25.9 | 2.03e-15 | 0 |
| dev nearest | 1.45e-2 | 4.88e-2 | ≈0 | ≈0 | ≈0 | ≈0 | – | – | – | 4.98e-4 | 0 |
| ESI corrected, zeroGradient walls | 3.30e-4 | 5.31e-3 | 1.62e-4 | 1.74e-3 | 4.39e-3 | 4.20e-2 | 27.5 | 12.1 | 27.1 | 1.25e-14 | 0.0014 |
| ESI corrected, calculated walls | 5.05e-5 | 2.45e-4 | 2.32e-5 | 9.89e-5 | 2.47e-3 | 4.55e-2 | 48.9 | 11.1 | 107 | 1.33e-14 | 0.0014 |
| ESI limited, zeroGradient walls | 3.83e-4 | 1.02e-2 | 1.89e-4 | 3.30e-3 | 4.48e-3 | 4.62e-2 | 27 | 11 | 23.7 | 1.25e-14 | 0 |
| ESI limited, calculated walls | 5.46e-5 | 1.64e-3 | 2.30e-5 | 9.37e-5 | 2.42e-3 | 4.55e-2 | 49.9 | 11.1 | 105 | 1.34e-14 | 0 |

#### hex60→hex93, disc

| method | one map L1 | one map Linf | one round trip L1 | one round trip Linf | 250 trips L1 | 250 trips Linf | gain L1 | gain Linf | growth | conservation drift | overshoot % |
|---|---|---|---|---|---|---|---|---|---|---|---|
| dev intersection | 6.72e-3 | 3.67e-1 | 5.85e-3 | 2.06e-1 | 1.28e-1 | 9.19e-1 | 1 | 1 | 21.8 | 3.68e-15 | 0 |
| dev nearest | 8.34e-3 | 7.35e-1 | ≈0 | ≈0 | ≈0 | ≈0 | – | – | – | 1.00e-3 | 0 |
| ESI corrected, zeroGradient walls | 6.67e-3 | 2.96e-1 | 3.40e-3 | 7.94e-2 | 4.04e-2 | 4.04e-1 | 3.16 | 2.27 | 11.9 | 2.62e-14 | 10.9 |
| ESI corrected, calculated walls | 6.67e-3 | 2.96e-1 | 3.40e-3 | 7.94e-2 | 4.03e-2 | 4.04e-1 | 3.17 | 2.27 | 11.9 | 2.62e-14 | 10.9 |
| ESI limited, zeroGradient walls | 4.32e-3 | 2.56e-1 | 3.04e-3 | 1.07e-1 | 3.15e-2 | 4.47e-1 | 4.06 | 2.06 | 10.4 | 2.24e-14 | 1.6 |
| ESI limited, calculated walls | 4.32e-3 | 2.56e-1 | 3.04e-3 | 1.07e-1 | 3.15e-2 | 4.47e-1 | 4.06 | 2.06 | 10.4 | 2.27e-14 | 1.6 |

#### hex93→hex60, linear

| method | one map L1 | one map Linf | one round trip L1 | one round trip Linf | 250 trips L1 | 250 trips Linf | gain L1 | gain Linf | growth | conservation drift | overshoot % |
|---|---|---|---|---|---|---|---|---|---|---|---|
| dev intersection | 1.49e-3 | 4.29e-3 | 6.01e-3 | 1.91e-2 | 1.16e-1 | 4.17e-1 | 1 | 1 | 19.3 | 1.90e-15 | 0 |
| dev nearest | 9.25e-3 | 2.55e-2 | 1.64e-2 | 5.38e-2 | 1.64e-2 | 5.38e-2 | 7.07 | 7.76 | 1 | 2.17e-4 | 0 |
| ESI corrected, zeroGradient walls | ≈0 | ≈0 | 3.12e-4 | 7.39e-3 | 4.34e-3 | 7.00e-2 | 26.7 | 5.96 | 13.9 | 5.70e-15 | 0 |
| ESI corrected, calculated walls | ≈0 | ≈0 | 1.19e-5 | 7.62e-4 | 5.60e-3 | 1.81e-1 | 20.7 | 2.3 | 469 | 4.97e-15 | 0 |
| ESI limited, zeroGradient walls | ≈0 | ≈0 | 3.16e-4 | 1.48e-2 | 4.37e-3 | 9.52e-2 | 26.5 | 4.38 | 13.8 | 5.55e-15 | 0 |
| ESI limited, calculated walls | ≈0 | ≈0 | 1.22e-5 | 1.26e-3 | 5.50e-3 | 1.56e-1 | 21.1 | 2.67 | 451 | 4.97e-15 | 0 |

#### hex93→hex60, narrow hill

| method | one map L1 | one map Linf | one round trip L1 | one round trip Linf | 250 trips L1 | 250 trips Linf | gain L1 | gain Linf | growth | conservation drift | overshoot % |
|---|---|---|---|---|---|---|---|---|---|---|---|
| dev intersection | 4.75e-4 | 4.92e-3 | 1.90e-3 | 2.17e-2 | 4.50e-2 | 3.89e-1 | 1 | 1 | 23.7 | 3.03e-15 | 0 |
| dev nearest | 2.90e-3 | 2.98e-2 | 4.78e-3 | 6.82e-2 | 4.78e-3 | 6.82e-2 | 9.42 | 5.71 | 1 | 2.74e-4 | 0 |
| ESI corrected, zeroGradient walls | 9.04e-6 | 7.47e-5 | 4.70e-5 | 4.61e-4 | 1.14e-3 | 6.52e-3 | 39.4 | 59.7 | 24.3 | 3.24e-14 | 0.3 |
| ESI corrected, calculated walls | 9.04e-6 | 7.47e-5 | 4.70e-5 | 4.61e-4 | 1.14e-3 | 6.52e-3 | 39.4 | 59.7 | 24.3 | 3.26e-14 | 0.3 |
| ESI limited, zeroGradient walls | 8.72e-6 | 7.47e-5 | 4.75e-5 | 3.31e-3 | 6.25e-4 | 1.74e-2 | 72.1 | 22.4 | 13.1 | 3.20e-14 | 0.014 |
| ESI limited, calculated walls | 8.72e-6 | 7.47e-5 | 4.75e-5 | 3.31e-3 | 6.25e-4 | 1.74e-2 | 72 | 22.4 | 13.2 | 3.20e-14 | 0.014 |

#### hex93→hex60, wide hill

| method | one map L1 | one map Linf | one round trip L1 | one round trip Linf | 250 trips L1 | 250 trips Linf | gain L1 | gain Linf | growth | conservation drift | overshoot % |
|---|---|---|---|---|---|---|---|---|---|---|---|
| dev intersection | 1.51e-3 | 4.97e-3 | 6.01e-3 | 2.16e-2 | 1.21e-1 | 5.22e-1 | 1 | 1 | 20.2 | 2.03e-15 | 0 |
| dev nearest | 9.37e-3 | 3.21e-2 | 1.57e-2 | 6.75e-2 | 1.57e-2 | 6.75e-2 | 7.73 | 7.74 | 1 | 1.13e-3 | 0 |
| ESI corrected, zeroGradient walls | 9.11e-6 | 4.15e-5 | 3.27e-4 | 5.31e-3 | 4.43e-3 | 5.04e-2 | 27.4 | 10.4 | 13.6 | 1.25e-14 | 0.0022 |
| ESI corrected, calculated walls | 9.11e-6 | 4.15e-5 | 4.77e-5 | 2.33e-4 | 2.54e-3 | 5.82e-2 | 47.8 | 8.97 | 53.2 | 1.33e-14 | 0.0022 |
| ESI limited, zeroGradient walls | 9.61e-6 | 7.53e-5 | 3.80e-4 | 1.02e-2 | 4.52e-3 | 5.57e-2 | 26.8 | 9.37 | 11.9 | 1.25e-14 | 0 |
| ESI limited, calculated walls | 9.12e-6 | 4.15e-5 | 5.13e-5 | 1.63e-3 | 2.48e-3 | 5.82e-2 | 48.8 | 8.97 | 48.4 | 1.33e-14 | 0 |

#### hex93→hex60, disc

| method | one map L1 | one map Linf | one round trip L1 | one round trip Linf | 250 trips L1 | 250 trips Linf | gain L1 | gain Linf | growth | conservation drift | overshoot % |
|---|---|---|---|---|---|---|---|---|---|---|---|
| dev intersection | 2.58e-3 | 1.28e-1 | 8.38e-3 | 3.81e-1 | 1.30e-1 | 9.19e-1 | 1 | 1 | 15.5 | 3.53e-15 | 0 |
| dev nearest | 5.17e-3 | 4.41e-1 | 8.61e-3 | 1.00 | 8.61e-3 | 1.00 | 15 | 0.919 | 1 | 4.72e-3 | 0 |
| ESI corrected, zeroGradient walls | 1.84e-3 | 1.04e-1 | 7.10e-3 | 2.95e-1 | 4.26e-2 | 4.39e-1 | 3.04 | 2.1 | 6 | 2.62e-14 | 10.9 |
| ESI corrected, calculated walls | 1.84e-3 | 1.04e-1 | 7.10e-3 | 2.95e-1 | 4.25e-2 | 4.39e-1 | 3.05 | 2.1 | 5.99 | 2.62e-14 | 10.9 |
| ESI limited, zeroGradient walls | 1.51e-3 | 9.72e-2 | 5.03e-3 | 2.60e-1 | 3.34e-2 | 4.99e-1 | 3.88 | 1.84 | 6.63 | 2.24e-14 | 1.6 |
| ESI limited, calculated walls | 1.51e-3 | 9.72e-2 | 5.03e-3 | 2.60e-1 | 3.33e-2 | 4.99e-1 | 3.88 | 1.84 | 6.63 | 2.25e-14 | 1.6 |


### Polygonal pair (60² hexahedra, cfMesh polygonal prisms)

#### hex60→poly, linear

| method | one map L1 | one map Linf | one round trip L1 | one round trip Linf | 250 trips L1 | 250 trips Linf | gain L1 | gain Linf | growth | conservation drift | overshoot % |
|---|---|---|---|---|---|---|---|---|---|---|---|
| dev intersection | 5.81e-3 | 2.66e-2 | 3.50e-3 | 1.01e-2 | 5.47e-2 | 3.75e-1 | 1 | 1 | 15.6 | 5.99e-15 | 0 |
| dev nearest | 1.42e-2 | 4.17e-2 | ≈0 | ≈0 | ≈0 | ≈0 | – | – | – | 3.59e-4 | 0 |
| ESI corrected, zeroGradient walls | 3.36e-4 | 1.13e-2 | 1.30e-4 | 2.07e-3 | 3.56e-3 | 5.07e-2 | 15.4 | 7.39 | 27.4 | 2.48e-15 | 0 |
| ESI corrected, calculated walls | 2.76e-11 | 8.04e-8 | 2.00e-5 | 3.46e-4 | 2.46e-3 | 9.15e-2 | 22.3 | 4.09 | 123 | 2.92e-15 | 0 |
| ESI limited, zeroGradient walls | 3.40e-4 | 1.89e-2 | 1.32e-4 | 4.22e-3 | 3.60e-3 | 7.98e-2 | 15.2 | 4.69 | 27.2 | 2.63e-15 | 0 |
| ESI limited, calculated walls | 2.76e-11 | 8.04e-8 | 2.00e-5 | 3.46e-4 | 2.44e-3 | 9.07e-2 | 22.4 | 4.13 | 122 | 2.92e-15 | 0 |

#### hex60→poly, narrow hill

| method | one map L1 | one map Linf | one round trip L1 | one round trip Linf | 250 trips L1 | 250 trips Linf | gain L1 | gain Linf | growth | conservation drift | overshoot % |
|---|---|---|---|---|---|---|---|---|---|---|---|
| dev intersection | 1.85e-3 | 3.21e-2 | 1.13e-3 | 1.08e-2 | 4.84e-2 | 3.55e-1 | 1 | 1 | 42.8 | 4.89e-8 | 0 |
| dev nearest | 4.52e-3 | 4.73e-2 | ≈0 | ≈0 | ≈0 | ≈0 | – | – | – | 7.38e-3 | 0 |
| ESI corrected, zeroGradient walls | 5.65e-5 | 7.29e-4 | 1.82e-5 | 1.76e-4 | 9.04e-4 | 4.82e-3 | 53.5 | 73.6 | 49.6 | 3.60e-9 | 0.38 |
| ESI corrected, calculated walls | 5.65e-5 | 7.29e-4 | 1.82e-5 | 1.76e-4 | 9.04e-4 | 4.82e-3 | 53.5 | 73.6 | 49.6 | 3.60e-9 | 0.38 |
| ESI limited, zeroGradient walls | 5.44e-5 | 3.31e-3 | 1.50e-5 | 4.80e-4 | 3.26e-4 | 1.52e-2 | 149 | 23.3 | 21.7 | 4.04e-9 | 0.026 |
| ESI limited, calculated walls | 5.44e-5 | 3.31e-3 | 1.50e-5 | 4.80e-4 | 3.27e-4 | 1.52e-2 | 148 | 23.3 | 21.8 | 4.04e-9 | 0.027 |

#### hex60→poly, wide hill

| method | one map L1 | one map Linf | one round trip L1 | one round trip Linf | 250 trips L1 | 250 trips Linf | gain L1 | gain Linf | growth | conservation drift | overshoot % |
|---|---|---|---|---|---|---|---|---|---|---|---|
| dev intersection | 5.91e-3 | 2.96e-2 | 3.65e-3 | 1.00e-2 | 1.03e-1 | 2.58e-1 | 1 | 1 | 28.2 | 1.73e-8 | 0 |
| dev nearest | 1.43e-2 | 5.03e-2 | ≈0 | ≈0 | ≈0 | ≈0 | – | – | – | 7.07e-4 | 0 |
| ESI corrected, zeroGradient walls | 3.54e-4 | 7.85e-3 | 1.30e-4 | 1.52e-3 | 3.34e-3 | 3.56e-2 | 30.9 | 7.26 | 25.6 | 2.93e-9 | 0.014 |
| ESI corrected, calculated walls | 5.89e-5 | 3.89e-4 | 3.62e-5 | 3.50e-4 | 1.14e-3 | 1.69e-2 | 90.5 | 15.3 | 31.5 | 2.93e-9 | 0.014 |
| ESI limited, zeroGradient walls | 4.11e-4 | 1.50e-2 | 1.67e-4 | 4.12e-3 | 3.46e-3 | 4.13e-2 | 29.8 | 6.26 | 20.7 | 2.93e-9 | 0 |
| ESI limited, calculated walls | 6.11e-5 | 1.62e-3 | 3.30e-5 | 2.91e-4 | 1.13e-3 | 1.66e-2 | 91.1 | 15.6 | 34.3 | 2.93e-9 | 0 |

#### hex60→poly, disc

| method | one map L1 | one map Linf | one round trip L1 | one round trip Linf | 250 trips L1 | 250 trips Linf | gain L1 | gain Linf | growth | conservation drift | overshoot % |
|---|---|---|---|---|---|---|---|---|---|---|---|
| dev intersection | 6.79e-3 | 7.89e-1 | 5.52e-3 | 1.94e-1 | 1.46e-1 | 5.83e-1 | 1 | 1 | 26.5 | 4.67e-8 | 0 |
| dev nearest | 7.59e-3 | 8.79e-1 | ≈0 | ≈0 | ≈0 | ≈0 | – | – | – | 3.36e-3 | 0 |
| ESI corrected, zeroGradient walls | 6.88e-3 | 5.16e-1 | 3.05e-3 | 7.84e-2 | 4.00e-2 | 4.15e-1 | 3.65 | 1.4 | 13.1 | 2.79e-9 | 16.2 |
| ESI corrected, calculated walls | 6.88e-3 | 5.16e-1 | 3.05e-3 | 7.84e-2 | 4.00e-2 | 4.15e-1 | 3.66 | 1.4 | 13.1 | 2.79e-9 | 16.2 |
| ESI limited, zeroGradient walls | 4.40e-3 | 5.60e-1 | 2.97e-3 | 1.04e-1 | 3.19e-2 | 4.13e-1 | 4.59 | 1.41 | 10.7 | 2.00e-9 | 5.2 |
| ESI limited, calculated walls | 4.40e-3 | 5.60e-1 | 2.97e-3 | 1.04e-1 | 3.19e-2 | 4.13e-1 | 4.59 | 1.41 | 10.7 | 1.99e-9 | 5.2 |

#### poly→hex60, linear

| method | one map L1 | one map Linf | one round trip L1 | one round trip Linf | 250 trips L1 | 250 trips Linf | gain L1 | gain Linf | growth | conservation drift | overshoot % |
|---|---|---|---|---|---|---|---|---|---|---|---|
| dev intersection | 1.32e-3 | 4.11e-3 | 6.53e-3 | 2.90e-2 | 5.54e-2 | 3.93e-1 | 1 | 1 | 8.48 | 6.28e-15 | 0 |
| dev nearest | 8.23e-3 | 1.97e-2 | 1.43e-2 | 4.70e-2 | 1.43e-2 | 4.70e-2 | 3.88 | 8.35 | 1 | 3.40e-4 | 0 |
| ESI corrected, zeroGradient walls | 2.01e-5 | 4.01e-4 | 3.40e-4 | 1.13e-2 | 3.69e-3 | 6.44e-2 | 15 | 6.1 | 10.9 | 2.48e-15 | 0 |
| ESI corrected, calculated walls | 1.98e-5 | 3.46e-4 | 1.73e-5 | 4.04e-4 | 2.58e-3 | 1.22e-1 | 21.5 | 3.22 | 149 | 2.92e-15 | 0 |
| ESI limited, zeroGradient walls | 2.01e-5 | 4.01e-4 | 3.43e-4 | 1.92e-2 | 3.73e-3 | 9.73e-2 | 14.8 | 4.04 | 10.9 | 2.34e-15 | 0 |
| ESI limited, calculated walls | 1.98e-5 | 3.46e-4 | 1.74e-5 | 4.63e-4 | 2.56e-3 | 1.14e-1 | 21.6 | 3.45 | 147 | 2.92e-15 | 0 |

#### poly→hex60, narrow hill

| method | one map L1 | one map Linf | one round trip L1 | one round trip Linf | 250 trips L1 | 250 trips Linf | gain L1 | gain Linf | growth | conservation drift | overshoot % |
|---|---|---|---|---|---|---|---|---|---|---|---|
| dev intersection | 4.16e-4 | 3.78e-3 | 2.09e-3 | 3.10e-2 | 4.85e-2 | 3.57e-1 | 1 | 1 | 23.2 | 4.89e-8 | 0 |
| dev nearest | 2.47e-3 | 2.36e-2 | 4.67e-3 | 5.52e-2 | 4.67e-3 | 5.52e-2 | 10.4 | 6.48 | 1 | 1.12e-2 | 0 |
| ESI corrected, zeroGradient walls | 8.10e-6 | 6.44e-5 | 5.42e-5 | 7.65e-4 | 9.16e-4 | 5.22e-3 | 52.9 | 68.5 | 16.9 | 3.60e-9 | 0.38 |
| ESI corrected, calculated walls | 8.10e-6 | 6.44e-5 | 5.42e-5 | 7.65e-4 | 9.16e-4 | 5.22e-3 | 52.9 | 68.5 | 16.9 | 3.60e-9 | 0.38 |
| ESI limited, zeroGradient walls | 7.68e-6 | 5.98e-5 | 5.17e-5 | 3.34e-3 | 3.35e-4 | 1.85e-2 | 145 | 19.4 | 6.48 | 4.04e-9 | 0.026 |
| ESI limited, calculated walls | 7.68e-6 | 5.98e-5 | 5.17e-5 | 3.34e-3 | 3.36e-4 | 1.85e-2 | 144 | 19.4 | 6.51 | 4.04e-9 | 0.027 |

#### poly→hex60, wide hill

| method | one map L1 | one map Linf | one round trip L1 | one round trip Linf | 250 trips L1 | 250 trips Linf | gain L1 | gain Linf | growth | conservation drift | overshoot % |
|---|---|---|---|---|---|---|---|---|---|---|---|
| dev intersection | 1.40e-3 | 3.92e-3 | 6.70e-3 | 2.73e-2 | 1.03e-1 | 2.76e-1 | 1 | 1 | 15.4 | 1.73e-8 | 0 |
| dev nearest | 8.29e-3 | 2.64e-2 | 1.50e-2 | 5.57e-2 | 1.50e-2 | 5.57e-2 | 6.91 | 4.94 | 1 | 1.10e-3 | 0 |
| ESI corrected, zeroGradient walls | 2.51e-5 | 4.02e-4 | 3.52e-4 | 7.76e-3 | 3.47e-3 | 4.78e-2 | 29.8 | 5.76 | 9.84 | 2.93e-9 | 0.014 |
| ESI corrected, calculated walls | 2.51e-5 | 3.04e-4 | 6.52e-5 | 5.07e-4 | 1.20e-3 | 2.13e-2 | 85.9 | 13 | 18.5 | 2.93e-9 | 0.014 |
| ESI limited, zeroGradient walls | 2.51e-5 | 3.87e-4 | 4.10e-4 | 1.47e-2 | 3.58e-3 | 5.53e-2 | 28.8 | 4.98 | 8.74 | 2.93e-9 | 0 |
| ESI limited, calculated walls | 2.51e-5 | 3.04e-4 | 6.63e-5 | 1.64e-3 | 1.19e-3 | 2.08e-2 | 87.1 | 13.3 | 17.9 | 2.93e-9 | 0 |

#### poly→hex60, disc

| method | one map L1 | one map Linf | one round trip L1 | one round trip Linf | 250 trips L1 | 250 trips Linf | gain L1 | gain Linf | growth | conservation drift | overshoot % |
|---|---|---|---|---|---|---|---|---|---|---|---|
| dev intersection | 2.47e-3 | 1.37e-1 | 8.40e-3 | 7.27e-1 | 1.48e-1 | 5.98e-1 | 1 | 1 | 17.7 | 4.68e-8 | 0 |
| dev nearest | 5.94e-3 | 5.49e-1 | 7.64e-3 | 1.00 | 7.64e-3 | 1.00 | 19.4 | 0.598 | 1 | 3.43e-3 | 0 |
| ESI corrected, zeroGradient walls | 1.71e-3 | 9.15e-2 | 7.16e-3 | 4.85e-1 | 4.23e-2 | 4.86e-1 | 3.51 | 1.23 | 5.9 | 2.81e-9 | 14.2 |
| ESI corrected, calculated walls | 1.71e-3 | 9.15e-2 | 7.16e-3 | 4.85e-1 | 4.22e-2 | 4.86e-1 | 3.51 | 1.23 | 5.9 | 2.81e-9 | 14.2 |
| ESI limited, zeroGradient walls | 1.57e-3 | 9.74e-2 | 5.20e-3 | 4.82e-1 | 3.39e-2 | 4.85e-1 | 4.38 | 1.23 | 6.52 | 2.04e-9 | 5.4 |
| ESI limited, calculated walls | 1.57e-3 | 9.74e-2 | 5.20e-3 | 4.82e-1 | 3.39e-2 | 4.85e-1 | 4.38 | 1.23 | 6.52 | 2.03e-9 | 5.4 |


### Control pair (60² and 113² hexahedra)

#### hex60→hex113, linear

| method | one map L1 | one map Linf | one round trip L1 | one round trip Linf | 250 trips L1 | 250 trips Linf | gain L1 | gain Linf | growth | conservation drift | overshoot % |
|---|---|---|---|---|---|---|---|---|---|---|---|
| dev intersection | 6.73e-3 | 1.95e-2 | 1.57e-3 | 4.56e-3 | 7.70e-2 | 3.76e-1 | 1 | 1 | 48.9 | 8.77e-16 | 0 |
| dev nearest | 1.44e-2 | 4.17e-2 | ≈0 | ≈0 | ≈0 | ≈0 | – | – | – | 2.65e-4 | 0 |
| ESI corrected, zeroGradient walls | 3.41e-4 | 9.77e-3 | 4.80e-5 | 7.39e-4 | 3.21e-3 | 4.50e-2 | 24 | 8.36 | 66.9 | 1.46e-15 | 0 |
| ESI corrected, calculated walls | ≈0 | ≈0 | ≈0 | ≈0 | 3.14e-3 | 1.31e-1 | 24.5 | 2.87 | – | 2.05e-15 | 0 |
| ESI limited, zeroGradient walls | 3.44e-4 | 1.95e-2 | 4.92e-5 | 2.05e-3 | 3.22e-3 | 5.99e-2 | 23.9 | 6.28 | 65.4 | 1.61e-15 | 0 |
| ESI limited, calculated walls | ≈0 | ≈0 | ≈0 | ≈0 | 3.11e-3 | 1.15e-1 | 24.7 | 3.27 | – | 2.05e-15 | 0 |

#### hex60→hex113, narrow hill

| method | one map L1 | one map Linf | one round trip L1 | one round trip Linf | 250 trips L1 | 250 trips Linf | gain L1 | gain Linf | growth | conservation drift | overshoot % |
|---|---|---|---|---|---|---|---|---|---|---|---|
| dev intersection | 2.12e-3 | 1.92e-2 | 6.12e-4 | 5.11e-3 | 3.87e-2 | 2.59e-1 | 1 | 1 | 63.2 | 2.65e-15 | 0 |
| dev nearest | 4.47e-3 | 4.88e-2 | ≈0 | ≈0 | ≈0 | ≈0 | – | – | – | 9.32e-4 | 0 |
| ESI corrected, zeroGradient walls | 6.82e-5 | 6.54e-4 | 1.20e-5 | 1.42e-4 | 1.33e-3 | 8.23e-3 | 29.1 | 31.5 | 110 | 1.95e-14 | 0.44 |
| ESI corrected, calculated walls | 6.82e-5 | 6.54e-4 | 1.20e-5 | 1.42e-4 | 1.33e-3 | 8.23e-3 | 29.1 | 31.5 | 110 | 1.95e-14 | 0.44 |
| ESI limited, zeroGradient walls | 7.12e-5 | 3.46e-3 | 9.32e-6 | 5.81e-4 | 7.43e-4 | 2.28e-2 | 52.1 | 11.4 | 79.7 | 1.95e-14 | 0.015 |
| ESI limited, calculated walls | 7.12e-5 | 3.46e-3 | 9.32e-6 | 5.81e-4 | 7.43e-4 | 2.28e-2 | 52.1 | 11.4 | 79.7 | 1.95e-14 | 0.015 |

#### hex60→hex113, wide hill

| method | one map L1 | one map Linf | one round trip L1 | one round trip Linf | 250 trips L1 | 250 trips Linf | gain L1 | gain Linf | growth | conservation drift | overshoot % |
|---|---|---|---|---|---|---|---|---|---|---|---|
| dev intersection | 6.79e-3 | 2.34e-2 | 1.66e-3 | 5.60e-3 | 9.80e-2 | 2.84e-1 | 1 | 1 | 58.9 | 9.21e-16 | 0 |
| dev nearest | 1.45e-2 | 5.05e-2 | ≈0 | ≈0 | ≈0 | ≈0 | – | – | – | 1.29e-4 | 0 |
| ESI corrected, zeroGradient walls | 3.73e-4 | 7.00e-3 | 4.84e-5 | 5.24e-4 | 3.40e-3 | 3.17e-2 | 28.8 | 8.98 | 70.3 | 1.23e-14 | 0.0092 |
| ESI corrected, calculated walls | 7.29e-5 | 3.43e-4 | 7.18e-6 | 3.30e-5 | 2.02e-3 | 2.81e-2 | 48.6 | 10.1 | 281 | 1.31e-14 | 0.0092 |
| ESI limited, zeroGradient walls | 4.30e-4 | 1.35e-2 | 6.19e-5 | 1.39e-3 | 3.57e-3 | 3.84e-2 | 27.5 | 7.41 | 57.6 | 1.23e-14 | 0 |
| ESI limited, calculated walls | 7.53e-5 | 1.70e-3 | 7.13e-6 | 2.83e-4 | 2.00e-3 | 2.12e-2 | 49 | 13.4 | 280 | 1.33e-14 | 0 |

#### hex60→hex113, disc

| method | one map L1 | one map Linf | one round trip L1 | one round trip Linf | 250 trips L1 | 250 trips Linf | gain L1 | gain Linf | growth | conservation drift | overshoot % |
|---|---|---|---|---|---|---|---|---|---|---|---|
| dev intersection | 7.23e-3 | 4.92e-1 | 4.59e-3 | 1.45e-1 | 1.22e-1 | 7.12e-1 | 1 | 1 | 26.7 | 7.67e-16 | 0 |
| dev nearest | 8.14e-3 | 8.03e-1 | ≈0 | ≈0 | ≈0 | ≈0 | – | – | – | 1.30e-3 | 0 |
| ESI corrected, zeroGradient walls | 7.45e-3 | 3.43e-1 | 2.60e-3 | 7.98e-2 | 3.95e-2 | 4.05e-1 | 3.09 | 1.76 | 15.2 | 1.92e-14 | 11.8 |
| ESI corrected, calculated walls | 7.45e-3 | 3.43e-1 | 2.60e-3 | 7.98e-2 | 3.95e-2 | 4.05e-1 | 3.1 | 1.76 | 15.2 | 1.92e-14 | 11.8 |
| ESI limited, zeroGradient walls | 4.74e-3 | 3.17e-1 | 2.45e-3 | 9.11e-2 | 3.08e-2 | 4.26e-1 | 3.97 | 1.67 | 12.6 | 1.84e-14 | 2.4 |
| ESI limited, calculated walls | 4.74e-3 | 3.17e-1 | 2.45e-3 | 9.11e-2 | 3.08e-2 | 4.26e-1 | 3.97 | 1.67 | 12.6 | 1.83e-14 | 2.4 |

#### hex113→hex60, linear

| method | one map L1 | one map Linf | one round trip L1 | one round trip Linf | 250 trips L1 | 250 trips Linf | gain L1 | gain Linf | growth | conservation drift | overshoot % |
|---|---|---|---|---|---|---|---|---|---|---|---|
| dev intersection | 4.18e-4 | 1.21e-3 | 6.80e-3 | 2.08e-2 | 7.75e-2 | 3.95e-1 | 1 | 1 | 11.4 | 1.02e-15 | 0 |
| dev nearest | 7.62e-3 | 2.18e-2 | 1.69e-2 | 4.42e-2 | 1.69e-2 | 4.42e-2 | 4.6 | 8.92 | 1 | 2.82e-4 | 0 |
| ESI corrected, zeroGradient walls | ≈0 | ≈0 | 3.41e-4 | 9.77e-3 | 3.32e-3 | 5.95e-2 | 23.3 | 6.63 | 9.74 | 1.61e-15 | 0 |
| ESI corrected, calculated walls | ≈0 | ≈0 | 4.83e-6 | 2.84e-4 | 3.31e-3 | 1.71e-1 | 23.4 | 2.3 | 686 | 2.05e-15 | 0 |
| ESI limited, zeroGradient walls | ≈0 | ≈0 | 3.44e-4 | 1.95e-2 | 3.34e-3 | 7.93e-2 | 23.2 | 4.98 | 9.68 | 1.61e-15 | 0 |
| ESI limited, calculated walls | ≈0 | ≈0 | 4.87e-6 | 4.72e-4 | 3.28e-3 | 1.39e-1 | 23.7 | 2.83 | 673 | 2.19e-15 | 0 |

#### hex113→hex60, narrow hill

| method | one map L1 | one map Linf | one round trip L1 | one round trip Linf | 250 trips L1 | 250 trips Linf | gain L1 | gain Linf | growth | conservation drift | overshoot % |
|---|---|---|---|---|---|---|---|---|---|---|---|
| dev intersection | 1.64e-4 | 1.36e-3 | 2.16e-3 | 2.01e-2 | 3.88e-2 | 2.75e-1 | 1 | 1 | 18 | 2.65e-15 | 0 |
| dev nearest | 2.36e-3 | 2.18e-2 | 5.05e-3 | 5.60e-2 | 5.05e-3 | 5.60e-2 | 7.69 | 4.91 | 1 | 1.96e-3 | 0 |
| ESI corrected, zeroGradient walls | 2.16e-6 | 2.39e-5 | 6.85e-5 | 6.40e-4 | 1.35e-3 | 8.81e-3 | 28.7 | 31.3 | 19.8 | 1.97e-14 | 0.44 |
| ESI corrected, calculated walls | 2.16e-6 | 2.39e-5 | 6.85e-5 | 6.40e-4 | 1.35e-3 | 8.81e-3 | 28.7 | 31.3 | 19.8 | 1.95e-14 | 0.44 |
| ESI limited, zeroGradient walls | 2.04e-6 | 2.71e-5 | 7.12e-5 | 3.45e-3 | 7.56e-4 | 2.62e-2 | 51.3 | 10.5 | 10.6 | 1.95e-14 | 0.016 |
| ESI limited, calculated walls | 2.04e-6 | 2.71e-5 | 7.12e-5 | 3.45e-3 | 7.56e-4 | 2.62e-2 | 51.3 | 10.5 | 10.6 | 1.95e-14 | 0.016 |

#### hex113→hex60, wide hill

| method | one map L1 | one map Linf | one round trip L1 | one round trip Linf | 250 trips L1 | 250 trips Linf | gain L1 | gain Linf | growth | conservation drift | overshoot % |
|---|---|---|---|---|---|---|---|---|---|---|---|
| dev intersection | 4.42e-4 | 1.48e-3 | 6.84e-3 | 2.49e-2 | 9.86e-2 | 3.00e-1 | 1 | 1 | 14.4 | 1.11e-15 | 0 |
| dev nearest | 7.69e-3 | 2.45e-2 | 1.64e-2 | 5.56e-2 | 1.64e-2 | 5.56e-2 | 6.02 | 5.4 | 1 | 1.98e-4 | 0 |
| ESI corrected, zeroGradient walls | 1.87e-6 | 1.20e-5 | 3.73e-4 | 7.00e-3 | 3.51e-3 | 4.17e-2 | 28.1 | 7.18 | 9.43 | 1.23e-14 | 0.0096 |
| ESI corrected, calculated walls | 1.87e-6 | 1.20e-5 | 7.31e-5 | 3.24e-4 | 2.08e-3 | 3.65e-2 | 47.3 | 8.22 | 28.5 | 1.31e-14 | 0.0096 |
| ESI limited, zeroGradient walls | 2.08e-6 | 2.63e-5 | 4.30e-4 | 1.35e-2 | 3.68e-3 | 5.13e-2 | 26.8 | 5.85 | 8.55 | 1.22e-14 | 0 |
| ESI limited, calculated walls | 1.87e-6 | 1.20e-5 | 7.47e-5 | 1.69e-3 | 2.08e-3 | 2.95e-2 | 47.4 | 10.2 | 27.9 | 1.31e-14 | 0 |

#### hex113→hex60, disc

| method | one map L1 | one map Linf | one round trip L1 | one round trip Linf | 250 trips L1 | 250 trips Linf | gain L1 | gain Linf | growth | conservation drift | overshoot % |
|---|---|---|---|---|---|---|---|---|---|---|---|
| dev intersection | 1.74e-3 | 1.07e-1 | 8.38e-3 | 5.00e-1 | 1.25e-1 | 7.37e-1 | 1 | 1 | 14.9 | 7.67e-16 | 0 |
| dev nearest | 5.10e-3 | 4.92e-1 | 8.39e-3 | 1.00 | 8.39e-3 | 1.00 | 14.9 | 0.737 | 1 | 7.09e-4 | 0 |
| ESI corrected, zeroGradient walls | 1.11e-3 | 8.10e-2 | 7.58e-3 | 3.44e-1 | 4.26e-2 | 4.77e-1 | 2.94 | 1.55 | 5.62 | 1.92e-14 | 11.6 |
| ESI corrected, calculated walls | 1.11e-3 | 8.10e-2 | 7.58e-3 | 3.44e-1 | 4.25e-2 | 4.77e-1 | 2.94 | 1.55 | 5.61 | 1.92e-14 | 11.6 |
| ESI limited, zeroGradient walls | 1.01e-3 | 8.10e-2 | 5.25e-3 | 3.15e-1 | 3.34e-2 | 5.15e-1 | 3.74 | 1.43 | 6.37 | 1.83e-14 | 1.6 |
| ESI limited, calculated walls | 1.01e-3 | 8.10e-2 | 5.25e-3 | 3.15e-1 | 3.35e-2 | 5.15e-1 | 3.74 | 1.43 | 6.37 | 1.81e-14 | 1.6 |

