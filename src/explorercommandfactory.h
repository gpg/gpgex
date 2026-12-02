/* explorercommandfactory.h - ExplorerCommand factory declaration
   Copyright (C) 2007 g10 Code GmbH

   This file is part of GpgEX.

   GpgEX is free software; you can redistribute it and/or
   modify it under the terms of the GNU Lesser General Public
   License as published by the Free Software Foundation; either
   version 2 of the License, or (at your option) any later version.

   GpgEX is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
   GNU Lesser General Public License for more details.

   You should have received a copy of the GNU Lesser General Public
   License along with this program; if not, write to the Free Software
   Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA
   02110-1301, USA.  */

#ifndef EXPLORERCOMMANDFACTORY_H
#define EXPLORERCOMMANDFACTORY_H

#include <unknwn.h>


/* Our class factory.  */
class ExplorerCommandFactory : public IClassFactory
{
public:
  ExplorerCommandFactory();
private:
  virtual ~ExplorerCommandFactory();

public:
  static ExplorerCommandFactory *instance();

  // IUnknown
  IFACEMETHOD(QueryInterface) (REFIID riid, void **ppv) override;
  IFACEMETHOD_(ULONG, AddRef) () override;
  IFACEMETHOD_(ULONG, Release) () override;

  // IClassFactory
  IFACEMETHOD(CreateInstance) (LPUNKNOWN punkOuter, REFIID iid,
                               void **ppv) override;
  IFACEMETHOD(LockServer) (BOOL fLock) override;

private:
    long _refcount = 1;
};

#endif	/* ! EXPLORERCOMMANDFACTORY_H */
