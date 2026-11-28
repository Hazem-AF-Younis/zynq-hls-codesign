# Hardware/software co-design on a Zynq FPGA (Vivado HLS)

Design assignments from EEDG 6370 Reconfigurable Systems at UT Dallas (Fall 2019), done in a two-person team with Pranav Jayaram. Each design starts as C/C++, is turned into a hardware IP block with Vivado high-level synthesis (HLS), is placed in a Vivado block design beside the Zynq's ARM core, and is driven from an ARM application that compares hardware and software run times.

![Vivado block design for the GCD accelerator](docs/block-design.png)

## Designs

| Folder | Design |
|---|---|
| `gcd/` | Euclid's greatest common divisor. HLS source and C testbench (`GCD_EUC.cpp`, `gcdeuctest.cpp`, plus an earlier version), and the ARM application that streams inputs over AXI-Stream with DMA and times the result (`arm_app_gcd*.c`). `RUNNING_ON_HARDWARE.txt` gives the steps for the Zybo Z7-10 board. |
| `ackermann/` | Ackermann function: HLS source and testbench. |
| `knn/` | ARM-side application for the k-nearest-neighbor accelerator. |
| `docs/` | Block design, C/RTL co-simulation result and a simulation waveform for the GCD design. |

Tools: Vivado HLS, Vivado Design Suite and Xilinx SDK (2019), Digilent Zybo Z7-10 board.

More projects: [hazem-af-younis.github.io/projects](https://hazem-af-younis.github.io/projects/)
