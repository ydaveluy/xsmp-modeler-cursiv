import { toXsmpIdentifier } from '../utils/path-utils.js';

export type XsmpStarterFileKind = 'catalogue' | 'configuration' | 'assembly' | 'link-base' | 'schedule';

export interface XsmpStarterFileTemplateOptions {
    readonly fileStem: string;
    readonly author: string;
    readonly date: string;
}

export interface XsmpStarterFileTemplate {
    readonly kind: XsmpStarterFileKind;
    readonly label: string;
    readonly extension: string;
    readonly fileName: string;
    readonly content: string;
}

interface XsmpStarterNaming {
    readonly fileStem: string;
    readonly namespaceSegment: string;
    readonly typeName: string;
    readonly instanceName: string;
    readonly qualifiedTypeName: string;
    readonly catalogueName: string;
    readonly configurationName: string;
    readonly assemblyName: string;
    readonly linkBaseName: string;
    readonly scheduleName: string;
}

const starterFileMetadata: Record<XsmpStarterFileKind, { label: string; extension: string }> = {
    catalogue: { label: 'Catalogue', extension: '.xsmpcat' },
    configuration: { label: 'Configuration', extension: '.xsmpcfg' },
    assembly: { label: 'Assembly', extension: '.xsmpasb' },
    'link-base': { label: 'Link Base', extension: '.xsmplnk' },
    schedule: { label: 'Schedule', extension: '.xsmpsed' },
};

export function getXsmpStarterFileKinds(): readonly XsmpStarterFileKind[] {
    return ['catalogue', 'configuration', 'assembly', 'link-base', 'schedule'];
}

export function getXsmpStarterFileLabel(kind: XsmpStarterFileKind): string {
    return starterFileMetadata[kind].label;
}

export const xsmpStarterFileDefaultStem = 'hello-world';

const starterContent: Record<XsmpStarterFileKind, (options: XsmpStarterFileTemplateOptions, naming: XsmpStarterNaming) => string> = {
    catalogue: createCatalogueTemplate,
    configuration: createConfigurationTemplate,
    assembly: createAssemblyTemplate,
    'link-base': createLinkBaseTemplate,
    schedule: createScheduleTemplate,
};

export function createXsmpStarterFileTemplate(
    kind: XsmpStarterFileKind,
    options: XsmpStarterFileTemplateOptions,
): XsmpStarterFileTemplate {
    const metadata = starterFileMetadata[kind];
    return {
        kind,
        label: metadata.label,
        extension: metadata.extension,
        fileName: `${options.fileStem}${metadata.extension}`,
        content: starterContent[kind](options, createStarterNaming(options.fileStem)),
    };
}

const cppKeywords = new Set([
    'alignas', 'alignof', 'and', 'and_eq', 'asm', 'auto', 'bitand', 'bitor', 'bool', 'break',
    'case', 'catch', 'char', 'char8_t', 'char16_t', 'char32_t', 'class', 'compl', 'concept',
    'const', 'consteval', 'constexpr', 'constinit', 'const_cast', 'continue', 'co_await',
    'co_return', 'co_yield', 'decltype', 'default', 'delete', 'do', 'double', 'dynamic_cast',
    'else', 'enum', 'explicit', 'export', 'extern', 'false', 'float', 'for', 'friend', 'goto',
    'if', 'inline', 'int', 'long', 'mutable', 'namespace', 'new', 'noexcept', 'not', 'not_eq',
    'nullptr', 'operator', 'or', 'or_eq', 'private', 'protected', 'public', 'register',
    'reinterpret_cast', 'requires', 'return', 'short', 'signed', 'sizeof', 'static',
    'static_assert', 'static_cast', 'struct', 'switch', 'template', 'this', 'thread_local',
    'throw', 'true', 'try', 'typedef', 'typeid', 'typename', 'union', 'unsigned', 'using',
    'virtual', 'void', 'volatile', 'wchar_t', 'while', 'xor', 'xor_eq'
]);

function createStarterNaming(fileStem: string): XsmpStarterNaming {
    const normalizedStem = stripStarterSuffixes(toXsmpIdentifier(fileStem).replace(/\W/g, '_'));
    const lower = normalizedStem.toLowerCase();
    const namespaceSegment = cppKeywords.has(lower) ? lower + '_' : lower;
    const typeName = toPascalCase(normalizedStem);
    const instanceName = toCamelCase(typeName);
    const catalogueBase = normalizedStem.endsWith('_catalogue') ? normalizedStem : `${namespaceSegment}_catalogue`;
    return {
        fileStem,
        namespaceSegment,
        typeName,
        instanceName,
        qualifiedTypeName: `demo.${namespaceSegment}.${typeName}`,
        catalogueName: catalogueBase,
        configurationName: `${typeName}Config`,
        assemblyName: `${typeName}Assembly`,
        linkBaseName: `${typeName}Links`,
        scheduleName: `${typeName}Schedule`,
    };
}

function stripStarterSuffixes(value: string): string {
    return value
        .replace(/(?:_configuration|_config|_assembly|_links|_link_base|_linkbase|_schedule)$/i, '')
        || value;
}

function createCatalogueTemplate(
    options: XsmpStarterFileTemplateOptions,
    naming: XsmpStarterNaming,
): string {
    return `/**
 * Hello World catalogue.
 * @title Hello World Catalogue
 * @creator ${options.author}
 * @date ${options.date}
 */
catalogue ${naming.catalogueName}

namespace demo::${naming.namespaceSegment}
{
    /**
     * Hello World model.
     * @uuid \${uuid}
     */
    public model ${naming.typeName}
    {
        entrypoint run

        output field Smp.Bool ready
        input field Smp.Bool enabled
    }
}
`;
}

function createConfigurationTemplate(
    options: XsmpStarterFileTemplateOptions,
    naming: XsmpStarterNaming,
): string {
    return `/**
 * Hello World configuration.
 * @title Hello World Configuration
 * @creator ${options.author}
 * @date ${options.date}
 */
configuration ${naming.configurationName}

/${naming.instanceName}: ${naming.qualifiedTypeName}
{
}
`;
}

function createAssemblyTemplate(
    options: XsmpStarterFileTemplateOptions,
    naming: XsmpStarterNaming,
): string {
    return `/**
 * Hello World assembly.
 * @title Hello World Assembly
 * @creator ${options.author}
 * @date ${options.date}
 */
assembly ${naming.assemblyName}

${naming.instanceName}: ${naming.qualifiedTypeName}
{
}
`;
}

function createLinkBaseTemplate(
    options: XsmpStarterFileTemplateOptions,
    naming: XsmpStarterNaming,
): string {
    return `/**
 * Hello World link base.
 * @title Hello World Link Base
 * @creator ${options.author}
 * @date ${options.date}
 */
link ${naming.linkBaseName} for ${naming.assemblyName}

/
{
    field link ready -> enabled
}
`;
}

function createScheduleTemplate(
    options: XsmpStarterFileTemplateOptions,
    naming: XsmpStarterNaming,
): string {
    return `/**
 * Hello World schedule.
 * @title Hello World Schedule
 * @creator ${options.author}
 * @date ${options.date}
 */
schedule <Root = "${naming.instanceName}"> ${naming.scheduleName}

task Tick on ${naming.qualifiedTypeName}
{
    trig run
}

event Tick simulation "PT1S"
`;
}

function toPascalCase(value: string): string {
    return value
        .split(/[_\W]+/)
        .filter(segment => segment.length > 0)
        .map(segment => segment.charAt(0).toUpperCase() + segment.slice(1))
        .join('');
}

function toCamelCase(value: string): string {
    return value.length > 0
        ? value.charAt(0).toLowerCase() + value.slice(1)
        : value;
}
