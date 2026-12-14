#pragma once

#include <deque>
#include <memory>

#include "../types/ExtractedInformation.h"

class ExtractionStorage
{
public:
    void push(std::unique_ptr<ExtractedInformation>);
    std::unique_ptr<ExtractedInformation> pop_and_return();
    bool empty() const;
private:
    std::deque<std::unique_ptr<ExtractedInformation>> _container;
};