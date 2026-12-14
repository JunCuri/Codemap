#pragma once

#include "Identifiers.h"

struct ExtractedInformation
{
    virtual ~ExtractedInformation() = default;
};

struct SymbolInformation : public ExtractedInformation
{
    SymbolInformation(CanonicalIdentifierView identifier)
    : _identifier(identifier)
    {}

    CanonicalIdentifier _identifier;
};

struct EdgeInformation : public ExtractedInformation
{
    EdgeInformation(CanonicalIdentifierView source, CanonicalIdentifierView target)
    : _source(source)
    , _target(target)
    {}

    CanonicalIdentifier _source;
    CanonicalIdentifier _target;
};