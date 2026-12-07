//
// E1Permit.cpp
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "E1ServiceArbitration.h"
#include "E1Permit.h"

#include <B1Base/B1Archive.h>

using namespace Ella;

E1Permit::E1Permit()
    : E1Permit(0, 0)
{
}

E1Permit::E1Permit(int32 resourceID, int32 permitNumber)
    : B1Object()
    , _resourceID("ResourceID", resourceID)
    , _permitNumber("PermitNumber", permitNumber)
{
}

E1Permit::E1Permit(E1Permit&& r) noexcept
    : E1Permit(r._resourceID.second, r._permitNumber.second)
{
}

E1Permit::~E1Permit()
{
}

void E1Permit::archiveTo(B1Archive* archive) const
{
    writeDataToArchive(_resourceID, archive);
    writeDataToArchive(_permitNumber, archive);
}

void E1Permit::unarchiveFrom(const B1Archive& archive)
{
    readDataFromArchive(archive, &_resourceID);
    readDataFromArchive(archive, &_permitNumber);
}
