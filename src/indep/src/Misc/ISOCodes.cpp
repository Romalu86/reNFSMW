#include "../online/WebOfferUG2.hpp"
#include "BuildRegion.hpp"
#include "../frontend/Database/FEDatabase.hpp"

const char* ISOCodes::GetCountryISOCode()
{
    const char* country=FEDatabase->GetOnlineSettings()->CountryCode;
    return country[0]?country:BuildRegion::GetCountryISOCode();
}
