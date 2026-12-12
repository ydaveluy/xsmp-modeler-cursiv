# SMP Tool

`smp` generates SMP XML artifacts from XSMP models.

## When to use it

Use the SMP tool when you want XSMP sources to produce standard SMP artifacts such as:

- catalogue XML
- package XML
- configuration XML
- assembly XML
- link base XML
- schedule XML

## How to enable it

Add this to `xsmp.project`:

```text
tool 'smp'
```

## What it adds

The tool contributes generation of SMP XML artifacts under:

```text
smdl-gen/
```

Typical outputs include files such as:

- `.smpcat`
- `.smppkg`
- `.smpcfg`
- `.smpasb`
- `.smplnk`
- `.smpsed`

depending on which XSMP documents exist in the project.

## Typical project snippet

```text
project 'orbitalsegment'
source 'smdl'
tool 'smp'
```

## Expected result

After a successful generation, `smdl-gen/` contains SMP XML files that correspond to the XSMP documents found in the project sources.

## String template values and the published XSD

The published SMP Level 2 schema declares `StringArgument/@Value` as
`Assembly:Name`. Its pattern accepts ASCII letters, digits, underscores and
`{parameter}` placeholders. It excludes path separators such as `/` and `.`.
The port checks this rule for string defaults in assemblies and schedules, and
for string arguments passed to assembly instances and task executions.
Clause 4.2.4.4 describes using a parameter for a schedule root path. The
published schema for its serialized value is `xml/Smdl/Assembly.xsd` in the
Level 2 bundle. [ECSS-E-ST-40-08C and accompanying schemas](https://ecss.nl/standard/ecss-e-st-40-08c-simulation-modelling-platform-level-2-5-august-2025/).

For example, XSMP Modeler 2.1.0 accepts `"/System"` as the default in a
schedule and writes it to `Value`. That XML fails validation against
`Assembly.xsd`. Supply the component name as the parameter and put any required
separators in the path expression that uses it.

```xsmp
schedule <root: string = "System"> MissionSchedule
```

## Model implementations

With the SMP tool enabled, a model instance needs an implementation that the
Level 2 schema can represent. A quoted factory UUID is written unchanged.
Both `"vendor.Device"` and `"vendor::Device"` produce
`Implementation="vendor::Device"`. A container can supply a default component
for a child. A factory name containing a control character or a template such
as `"vendor::Device<1>"` produces a diagnostic before project generation.

When the implementation is an external factory, its members can still be
referenced explicitly with `unsafe`, for example `call unsafe reset()`. A
checked reference requires a component declaration that supplies the member.
Within an assembly, `configure .` configures the current instance and
`configure Child` configures its child named `Child`.

## Characters that XML cannot hold

Any character is a valid value in XSMP, but XML 1.0 cannot hold most control characters, U+FFFE and U+FFFF, not even as `&#0;`. The SMP tool writes each of their bytes as `\xHH`, and reading the file back gives the same value:

| XSMP value | In the XML |
| --- | --- |
| `'\0'` | `\x00` |
| `"a\x01b"` | `a\x01b` |
| `"\uFFFE"` | `\xEF\xBF\xBE` |
| `"C:\\dir"` | `C:\dir` |
| `"\\x01"` | `\x5Cx01` |

Any other text stays as it is, backslashes included. Only a backslash that would read as such an escape is written `\x5C`.

## `nullptr`

SMP XML has no form for `nullptr`, so such a value is left out. In ECSS SMP 2025, the default of a parameter is C++ text and keeps its `nullptr`.
