# Compatibility with XSMP Modeler

The Cursiv port uses its own version, 0.1.0. Its reference for language
behavior and generation is XSMP Modeler 2.1.0. [Upstream revision 6a6902c](https://github.com/ThalesGroup/xsmp-modeler/commit/6a6902c).
The following differences affect projects exchanged between the two tools.

| Area | Behavior in the Cursiv port |
| --- | --- |
| SMP string template values | Validation applies the Level 2 `Assembly:Name` pattern to defaults and arguments. Put path separators in the expression that uses a parameter. [SMP tool](../tools/smp.md#string-template-values-and-the-published-xsd) |
| SMP assemblies | The exporter requires a factory UUID or a name representable by `Assembly:UuidOrTypeName`, including for models referenced by string. [Model implementations](../tools/smp.md#model-implementations) |
| SMP identifiers and text | Generated IDs distinguish a schedule from a task of the same name. The exporter escapes bytes that XML 1.0 cannot represent in free text, and the importer decodes them on reading. [XML text](../tools/smp.md#characters-that-xml-cannot-hold) |
| SMP values and metadata | Floating-point infinities use the XSD spellings `INF` and `-INF`. Indexed array values retain their start index. Export preserves descriptions on assembly instances and schedule activities. |
| SMP import | The importer uses pugixml. The two parsers can accept different malformed inputs. The port retains explicit deployment IDs that regeneration would otherwise change and preserves representable defaults and escaped string values. |
| C++ registration | A `UInt64` upper bound above `INT64_MAX` produces a warning. The generated registry call uses `INT64_MAX`, the largest upper bound that `AddIntegerType` accepts. The XSMP type still has its declared range. |
| C++ output | The port adds no generator-version banner of its own and can use octal escapes for character values. The ESA CDK generator excludes static operations from instance invocation. The port generates definitions for string constants on interfaces, includes the defining SMP headers and evaluates numeric built-ins used in constant expressions. |
| AsciiDoc | Generated tables protect values containing AsciiDoc markup and preserve array start indices. Generated Mermaid class diagrams use Mermaid's tilde syntax for generic types. |

The published Level 2 schedule schema imports the 2019 core namespace and
references `DayTimeDuration`, which first appears in the 2025 core schema.
The offline validation bundle supplies that published 2025 definition in the
imported namespace and resolves the remaining imports locally.

The editor uses the Cursiv language services. Formatting, diagnostic ranges
and completion lists can differ, particularly in incomplete source and in
read-only XSMP views of imported XML.

## Verification against 6a6902c

The public CLIs were run on the same inputs with the same project selection,
locale and time zone. The comparison covered both ECSS editions, the XSMP SDK,
ESA CDK and TAS MDK profiles, and the SMP, AsciiDoc and Python tools.

| Check | Result on the comparison corpus |
| --- | --- |
| Project validation and generation | The two CLIs agreed on acceptance for 241 of 254 runs. Six upstream example runs used schedule defaults containing `/`. Six runs exceeded the registry's signed upper bound. One used an escaped string accepted by the port. |
| Generated C++ | Clang compiled 1,026 pairs of translation units to identical optimized functions and globals. Fifteen additional units compiled only with the port. Both outputs failed to compile for 13 ESA CDK example units involving enum conversion or publication. |
| TAS MDK | A model with a dependency on `TasMdk.Model` produced the same 19 output paths in each edition. C++ tokens, Python syntax trees and manifest contents agreed. This profile was checked at source level. |
| Generated SMP XML | All 185 documents emitted by the port passed the applicable XSD. Eighteen of the 223 documents emitted by XSMP Modeler failed XML parsing or XSD validation. These counts include repetitions across editions and profiles. |
| SMP import | The port imported all 71 inputs. XSMP Modeler imported 65. Four of those 65 outputs were byte-identical. Differences include documentation layout, preserved IDs, parameter defaults and resolved XLinks. |
| Editor | Of 67 completion cases and 25 navigation and rename cases, the port passed all 92. XSMP Modeler passed 63 completion cases and 24 navigation cases using the same client requests and assertions. |
