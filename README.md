# Quick Machine X

A modern, cross-platform C++ rewrite of **Quick Machine**, an open-source tool for the rapid design and transient simulation of switched reluctance motors using finite element analysis.

## Relationship to the Original Project

This project is a complete rewrite of the original **Quick Machine** software (2012–2013).

- **Original developer**: Michael Janes
- **Original support**: Dakota Power LLC (Rapid City, South Dakota)
- **Original project**: [Google Code – quick-machine](https://code.google.com/archive/p/quick-machine/)
- **Original source archive**: [Revival_Quick-Machine](https://github.com/gregoriooluse/Revival_Quick-Machine)

The original application was written in C# / Windows Forms and is preserved in the repository linked above. This repository contains a new implementation written in C++ with the goal of being cross-platform (Linux first), more maintainable, and compatible with modern versions of FEMM.

## Goals

- Native C++ implementation
- Cross-platform (Linux, Windows, macOS)
- Integration with **FEMM 5**
- Replacement of MATLAB with open-source alternatives (Octave / Python)
- Improved performance and modern UI
- Preservation of the original design philosophy and workflows

## Status

Early development. The original C# source is being used as a functional reference while the core geometry, material, and FEMM export logic are reimplemented.

## License

This project is licensed under the **GNU General Public License v3**.

The original Quick Machine software was also released under the GPL v3. All original copyright notices and attribution are retained.

See the [LICENSE](LICENSE) file for the full license text.

## Building

(Coming soon — Qt 6 + CMake recommended)

## Contributing

Contributions are welcome. Please open an issue or pull request.

## Acknowledgments
Special thanks to Michael Janes and Dakota Power LLC for releasing the original Quick Machine under the GPL, which made this revival possible.
