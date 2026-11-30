# CommandLineParser

A small C++ library for parsing command-line arguments of the form `-name=value`, `-name value`, `-flag`, and value lists such as `-files=a.txt;b.txt`.

- Parses `argc`/`argv` directly, or a whole command line given as one string.
- Value lists are split on a separator (default `;`).
- Quoted values and backslash escapes are supported when you parse a single string.
- The prefix, the assignment character and the list separator can be changed.

## Integration

The library follows the KROIA CMake library template. To use it in another template project, copy [`CommandLineParser.cmake`](CommandLineParser.cmake) into that project's `dependencies/` folder. CMake then fetches this repository (branch `main`) with FetchContent and links it. Three targets are available: `CommandLineParser_shared`, `CommandLineParser_static` and `CommandLineParser_static_profile`.

In code, include the umbrella header:

```cpp
#include "CommandLineParser.h"
```

Everything is in the `CommandLineParser` namespace.

## Usage

### Parse `argc` / `argv`

```cpp
#include "CommandLineParser.h"
#include <iostream>

int main(int argc, char* argv[])
{
	CommandLineParser::ArgumentList args;
	args.parse(argc, argv);

	if (args.hasArgument("verbose"))
		std::cout << "verbose mode\n";

	std::string output;
	if (args.getValueIfExists("out", output))
		std::cout << "writing to " << output << "\n";

	for (const auto& file : args.getArgument("files").getValues())
		std::cout << "input: " << file << "\n";
}
```

```
app.exe -verbose -out=result.txt -files=a.txt;b.txt
app.exe --out result.txt
```

### Parse a string

```cpp
CommandLineParser::ArgumentList args;
args.parse(std::string("-name=\"John Doe\" -tags=a;b;\"c;d\" -debug"));

args.getArgument("name").getValue();      // "John Doe"
args.getArgument("tags").getValues();     // { "a", "b", "c;d" }
args.hasArgument("debug");                // true
```

### Aliases

```cpp
if (args.hasArgument(std::vector<std::string>{ "h", "help" }))   // true if either one is present
	printHelp();
```

### Iterate over all arguments

`ArgumentList` is a `std::vector<Argument>`:

```cpp
for (const auto& arg : args)
{
	std::cout << arg.getName();
	for (size_t i = 0; i < arg.getValueCount(); ++i)
		std::cout << " " << arg.getValue(i);
	std::cout << "\n";
}
```

### Change the syntax

These settings are static, so they apply to the whole process. Set them before parsing:

```cpp
using CommandLineParser::Argument;
Argument::setArgumentPrefix("/");       // default "-"
Argument::setArgumentAssignment(":");   // default "="
Argument::setValueListSeparator(",");   // default ";"
// now: app.exe /out:result.txt /files:a.txt,b.txt
```

## Parsing rules

| Input | Result |
|---|---|
| `-name=value` | `name` with one value |
| `-name value` | Same, `argv` only. The next token becomes the value if it has no prefix. |
| `--name` | Treated like `-name` (`argv` only) |
| `-flag` | `flag` with a single empty value (`getValueCount() == 1`, `getValue() == ""`) |
| `-list=a;b;c` | `list` with values `a`, `b`, `c`. Empty entries are dropped. |
| `-name="a b"`, `\"` | Quotes group text and `\` escapes the next character. Applies to string parsing only; with `argv`, the shell already handles quoting. |
| Same name twice | The first occurrence wins |
| Tokens without the prefix | Ignored, unless they are consumed as the value of the preceding argument |

Names start with a letter, followed by letters, digits, `_` or `-`.

`getArgument(name)` returns a copy. If the name is missing, the copy has an empty name and a single empty value, so check with `hasArgument` first when the difference matters. Since 1.1.0 it is safe to call `getValues()` / `getValue()` directly on the returned copy, for example in a range-for.

`getValue(i)` and `getName(i)` with an index past the end return an empty string (since 1.1.0).

## API

**`ArgumentList`** (a `std::vector<Argument>`)

| Method | Description |
|---|---|
| `bool parse(int argc, char* argv[])` | Clears the list and parses `argv[1..]`. |
| `bool parse(const std::string&)` | Clears the list and parses a command line. Returns `false` and leaves the list empty if an argument has no name. |
| `bool hasArgument(const std::string&)` | Returns whether the argument is present. |
| `bool hasArgument(const std::vector<std::string>&)` | Returns whether any of the given names is present. |
| `size_t findArgument(const std::string&)` | Returns the index, or `std::string::npos`. |
| `Argument getArgument(const std::string&)` | Returns a copy of the argument (see above for missing names). |
| `bool getValueIfExists(const std::string&, std::string& out)` | Writes the first value to `out` if the argument is present. |
| `void shrink()` | Removes duplicates and empty entries. `parse` calls it. |

**`Argument`**

| Method | Description |
|---|---|
| `getName(i = 0)`, `getNames()`, `getNameCount()` | Name or names; out-of-range `i` returns `""` |
| `getValue(i = 0)`, `getValues()`, `getValueCount()` | Value or values; out-of-range `i` returns `""` |
| `hasName(name)`, `hasAnyName(names)` | Name checks |
| `setValue`, `setValues`, `addValue`, `clearValues` | Change the values |
| `static parse(Argument& out, const std::string&)` | Parses a single argument |

## Building

Open the folder in Visual Studio (Open Folder, CMake presets), or run `build.bat`. The example is in [`examples/LibraryExample`](examples/LibraryExample) and the unit tests are in [`unittests/`](unittests).

## Changelog

| Version | Date | Summary |
|---|---|---|
| [1.1.0](changelogs/1.1.0.md) | unreleased | Fix dangling `getArgument(name).getValues()` (#1) |
