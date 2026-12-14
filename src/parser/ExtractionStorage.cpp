#include "../../include/parser/ExtractionStorage.h"

void ExtractionStorage::push(std::unique_ptr<ExtractedInformation> info)
{
    _container.push_back(std::move(info));
}

std::unique_ptr<ExtractedInformation> ExtractionStorage::pop_and_return()
{
    if (_container.empty())
        return nullptr;

    auto local_ptr = std::move(_container.front());
    _container.pop_front();

    return local_ptr;
}

bool ExtractionStorage::empty() const
{
    return _container.empty();
}