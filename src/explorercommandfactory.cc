/* explorercommandfactory.cc - ExplorerCommand factory implementation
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

#if HAVE_CONFIG_H
#include <config.h>
#endif

#include "explorercommandfactory.h"

#include "debug.h"
#include "explorercommand.h"
#include "main.h"

#include <windows.h>
#include <shlwapi.h>  // QISearch, easy way to implement QI

#include <new>  // std::nothrow


ExplorerCommandFactory::ExplorerCommandFactory ()
{
  TRACE_BEG (DEBUG_INIT, "ExplorerCommandFactory::ExplorerCommandFactory",
             this);

  gpgex_server::add_ref ();

  (void) TRACE_SUC ();
}

ExplorerCommandFactory::~ExplorerCommandFactory ()
{
  TRACE_BEG (DEBUG_INIT, "ExplorerCommandFactory::~ExplorerCommandFactory",
             this);

  gpgex_server::release ();

  (void) TRACE_SUC ();
}

IFACEMETHODIMP
ExplorerCommandFactory::QueryInterface (REFIID riid, void **ppv)
{
#define _TRACE_BEG12(a,b,c,d,e,f) TRACE_BEG12 (a,b,c,d,e,f)
  _TRACE_BEG12 (DEBUG_INIT, "ExplorerCommandFactory::QueryInterface", this,
                "riid=" GUID_FMT ", ppv=%p", GUID_ARG (riid), ppv);

  static const QITAB qit[] =
    {
      // first entry is also used if riid is IUnknown
      QITABENT(ExplorerCommandFactory, IClassFactory),
      { 0 }
    };
  return TRACE_RES (QISearch (this, qit, riid, ppv));
}


IFACEMETHODIMP_(ULONG)
ExplorerCommandFactory::AddRef ()
{
  (void) TRACE1 (DEBUG_INIT, "ExplorerCommandFactory::AddRef", this,
                 "new_refcount=%i", _refcount + 1);

  return InterlockedIncrement (&_refcount);
}


IFACEMETHODIMP_(ULONG)
ExplorerCommandFactory::Release ()
{
  (void) TRACE1 (DEBUG_INIT, "ExplorerCommandFactory::Release", this,
                 "new_refcount=%i", _refcount - 1);

  long count = InterlockedDecrement (&_refcount);
  if (count == 0)
    {
      delete this;
    }

  return count;
}


/* IClassFactory methods implementation.  */

IFACEMETHODIMP
ExplorerCommandFactory::CreateInstance (LPUNKNOWN punkOuter, REFIID riid,
                                        void **ppv)
{
#define _TRACE_BEG13(a,b,c,d,e,f,g) TRACE_BEG13 (a,b,c,d,e,f,g)
  _TRACE_BEG13 (DEBUG_INIT, "ExplorerCommandFactory::CreateInstance", this,
                "punkOuter=%lu, riid=" GUID_FMT ", ppv=%p",
                punkOuter, GUID_ARG (riid), ppv);

  /* Be nice to broken software.  */
  *ppv = NULL;

  /* Aggregation is not supported.  */
  if (punkOuter)
    {
      return TRACE_RES (CLASS_E_NOAGGREGATION);
    }

  ExplorerCommand *verb = new (std::nothrow) ExplorerCommand;
  if (!verb)
    {
      return TRACE_RES (E_OUTOFMEMORY);
    }

  HRESULT result = verb->QueryInterface (riid, ppv);
  verb->Release();

  return TRACE_RES (result);
}


IFACEMETHODIMP
ExplorerCommandFactory::LockServer (BOOL fLock)
{
  (void) TRACE1 (DEBUG_INIT, "ExplorerCommandFactory::LockServer", this,
                 "fLock=%s", fLock ? "true" : "false");

  if (fLock)
    gpgex_server::add_ref ();
  else
    gpgex_server::release ();

  return S_OK;
}
