//
// This is a derivative work. originally part of the LLVM Project.
// Licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// Copyright (c) 2023 Vinnie Falco (vinnie.falco@gmail.com)
//
// Official repository: https://github.com/cppalliance/mrdocs
//

#ifndef MRDOCS_API_METADATA_SYMBOL_RECORDTRANCHE_HPP
#define MRDOCS_API_METADATA_SYMBOL_RECORDTRANCHE_HPP

#include <mrdocs/Platform.hpp>
#include <mrdocs/Dom/LazyArray.hpp>
#include <mrdocs/Dom/LazyObject.hpp>
#include <mrdocs/Metadata/Symbol/SymbolID.hpp>
#include <mrdocs/Support/Describe.hpp>
#include <mrdocs/Support/MapReflectedType.hpp>
#include <vector>

namespace mrdocs {

/** A group of members that have the same access specifier.

    This struct represents a collection of symbols that share
    the same access specifier within a record.

    It includes one vector for each info type allowed in a
    record, and individual vectors for static functions, types,
    and function overloads.
*/
struct RecordTranche
{
    /** Namespace aliases declared with this access.
    */
    std::vector<SymbolID> NamespaceAliases;
    /** Typedefs and using aliases.
    */
    std::vector<SymbolID> Typedefs;
    /** Nested records.
    */
    std::vector<SymbolID> Records;
    /** Enumerations.
    */
    std::vector<SymbolID> Enums;
    /** Member functions.
    */
    std::vector<SymbolID> Functions;
    /** Static member functions.
    */
    std::vector<SymbolID> StaticFunctions;
    /** Data members.
    */
    std::vector<SymbolID> Variables;
    /** Static data members.
    */
    std::vector<SymbolID> StaticVariables;
    /** Member concepts.
    */
    std::vector<SymbolID> Concepts;
    /** Deduction guides in the class scope.
    */
    std::vector<SymbolID> Guides;
    /** Using-declarations that pull members into the class.
    */
    std::vector<SymbolID> Usings;
    /** Merged, name-sorted view of @ref Records and @ref Typedefs.

        Computed by `SortMembersFinalizer` using the same comparator as the
        other member lists, so the rendered "Types" table is a single sorted
        list rather than records followed by aliases.

        This field is intentionally excluded from the `MRDOCS_DESCRIBE_STRUCT`
        member list (it duplicates @ref Records and @ref Typedefs) and is
        exposed to the DOM via a dedicated `tag_invoke` overload below, so it
        does not appear in XML output, equality comparison, or corpus merge.
    */
    std::vector<SymbolID> Types;
};

MRDOCS_DESCRIBE_STRUCT(
    RecordTranche,
    (),
    (NamespaceAliases, Typedefs, Records, Enums, Functions,
     StaticFunctions, Variables, StaticVariables, Concepts, Guides, Usings)
)

/** Map a RecordTranche to the DOM, overlaying the merged `types` list.

    @param io The IO object to map into.
    @param T The RecordTranche to map.
    @param domCorpus The DomCorpus context.
*/
template <class IO>
void
tag_invoke(
    dom::LazyObjectMapTag,
    IO& io,
    RecordTranche const& T,
    DomCorpus const* domCorpus)
{
    mapReflectedType<true>(io, T, domCorpus);
    io.map("types", dom::LazyArray(T.Types, domCorpus));
}

/** Join every member list into a single view.
    @return Lazy view spanning all member categories.
*/
inline
auto
allMembers(RecordTranche const& T)
{
    // This is a trick to emulate views::concat in C++20
    return std::views::transform(
        std::views::iota(0, 11),
        [&T](int const i) -> auto const&
        {
            switch (i) {
                case 0: return T.NamespaceAliases;
                case 1: return T.Typedefs;
                case 2: return T.Records;
                case 3: return T.Enums;
                case 4: return T.Functions;
                case 5: return T.StaticFunctions;
                case 6: return T.Variables;
                case 7: return T.StaticVariables;
                case 8: return T.Concepts;
                case 9: return T.Guides;
                case 10: return T.Usings;
                default: throw std::out_of_range("Invalid index");
            }
        }
    ) | std::ranges::views::join;
}

} // mrdocs

#endif // MRDOCS_API_METADATA_SYMBOL_RECORDTRANCHE_HPP
