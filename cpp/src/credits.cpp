#include "credits.hpp"
#include <ostream>

namespace deanery
{

std::ostream& operator<<(std::ostream& out, const Credits& credits)
{
    return out << credits.m_value << " з.е.";
}

} // namespace deanery
