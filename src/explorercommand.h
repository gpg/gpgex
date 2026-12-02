/* explorercommand.h - ExplorerCommand declaration
   Copyright (C) 2026 g10 Code GmbH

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

#ifndef EXPLORERCOMMAND_H
#define EXPLORERCOMMAND_H

#include <shobjidl.h>


class ExplorerCommand : public IExplorerCommand, IObjectWithSite
{
public:
  ExplorerCommand();
private:
  virtual ~ExplorerCommand();

public:
  // IUnknown
  IFACEMETHOD(QueryInterface) (REFIID riid, void **ppv) override;
  IFACEMETHOD_(ULONG, AddRef) () override;
  IFACEMETHOD_(ULONG, Release) () override;

  // IExplorerCommand
  IFACEMETHOD(GetTitle) (IShellItemArray *, PWSTR *title) override;
  IFACEMETHOD(GetState) (IShellItemArray *, BOOL, EXPCMDSTATE *state) override;
  IFACEMETHOD(Invoke) (IShellItemArray *items, IBindCtx *) override;
  IFACEMETHOD(GetIcon) (IShellItemArray *, PWSTR *icon) override;
  IFACEMETHOD(GetToolTip) (IShellItemArray *, PWSTR *tooltip) override;
  IFACEMETHOD(GetCanonicalName) (GUID *canonicalName) override;
  IFACEMETHOD(GetFlags) (EXPCMDFLAGS *flags) override;
  IFACEMETHOD(EnumSubCommands) (IEnumExplorerCommand **commands) override;

  // IObjectWithSite
  IFACEMETHOD(SetSite) (IUnknown *site) override;
  IFACEMETHOD(GetSite) (REFIID riid, void **site) override;

private:
  long _refcount = 1;
  IUnknown* _site = nullptr;
};

#endif	/* ! EXPLORERCOMMAND_H */
