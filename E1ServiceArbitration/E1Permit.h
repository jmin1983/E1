//
// E1Permit.h
//
// Library: E1ServiceArbitration
// Package: E1ServiceArbitration
// Module:  E1ServiceArbitration
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _E1SERVICEARBITRATION_PERMIT_H
#define _E1SERVICEARBITRATION_PERMIT_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <B1Base/B1DataType.h>
#include <B1Base/B1Object.h>

namespace Ella {
    class E1Permit : public B1Object {
    public:
        E1Permit();
        E1Permit(int32 resourceID, int32 permitNumber);
        E1Permit(E1Permit&& r) noexcept;
        virtual ~E1Permit();
    protected:
        DataInt32 _resourceID;
        DataInt32 _permitNumber;    //  replication number when issued. a return is accepted only with the number held now.
    protected:
        void archiveTo(B1Archive* archive) const final;
        void unarchiveFrom(const B1Archive& archive) final;
    public:
        int32 resourceID() const { return _resourceID.second; }
        int32 permitNumber() const { return _permitNumber.second; }
    };
}   //  !Ella

#endif  // !_E1SERVICEARBITRATION_PERMIT_H
