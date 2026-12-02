/* explorercommand.h - ExplorerCommand implementation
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

#if HAVE_CONFIG_H
#include <config.h>
#endif

#include "explorercommand.h"

#include "client.h"
#include "debug.h"
#include "i18n.h"
#include "guid.h"
#include "main.h"

#include "microsoft_shellhelpers.h"

#include <gpg-error.h>

#include <string>
#include <utility>

#include <shlwapi.h> // for IUnknown_GetWindow, and QISearch (easy way to implement QueryInterface)

ExplorerCommand::ExplorerCommand ()
{
  TRACE_BEG (DEBUG_CONTEXT_MENU, "ExplorerCommand::ExplorerCommand", this);

  gpgex_server::add_ref ();

  (void) TRACE_SUC ();
}

ExplorerCommand::~ExplorerCommand ()
{
  TRACE_BEG (DEBUG_CONTEXT_MENU, "ExplorerCommand::~ExplorerCommand", this);

  SafeRelease(&_site);
  gpgex_server::release ();

  (void) TRACE_SUC ();
}

IFACEMETHODIMP
ExplorerCommand::QueryInterface (REFIID riid, void **ppv)
{
#define _TRACE_BEG12(a,b,c,d,e,f) TRACE_BEG12 (a,b,c,d,e,f)
  _TRACE_BEG12 (DEBUG_CONTEXT_MENU, "ExplorerCommand::QueryInterface", this,
                "riid=" GUID_FMT ", ppv=%p", GUID_ARG (riid), ppv);

  static const QITAB qit[] =
    {
      // first entry is also used if riid is IUnknown
      QITABENT(ExplorerCommand, IExplorerCommand),
      QITABENT(ExplorerCommand, IObjectWithSite),
      { 0 }
    };
  return TRACE_RES (QISearch (this, qit, riid, ppv));
}

IFACEMETHODIMP_(ULONG)
ExplorerCommand::AddRef ()
{
  (void) TRACE1 (DEBUG_CONTEXT_MENU, "ExplorerCommand::AddRef", this,
                 "new_refcount=%i", _refcount + 1);

  return InterlockedIncrement (&_refcount);
}


IFACEMETHODIMP_(ULONG)
ExplorerCommand::Release ()
{
  (void) TRACE1 (DEBUG_CONTEXT_MENU, "ExplorerCommand::Release", this,
                 "new_refcount=%i", _refcount - 1);

  long count = InterlockedDecrement (&_refcount);
  if (count == 0)
    {
      delete this;
    }

  return count;
}

IFACEMETHODIMP
ExplorerCommand::GetTitle (IShellItemArray *items, PWSTR *title)
{
  TRACE_BEG2 (DEBUG_CONTEXT_MENU, "ExplorerCommand::GetTitle", this,
              "items=%p, title=%p", items, title);

  return TRACE_RES (SHStrDup (_("Sign and encrypt"), title));
}

IFACEMETHODIMP
ExplorerCommand::GetState (IShellItemArray *items, BOOL okToBeSlow, EXPCMDSTATE *state)
{
  TRACE_BEG3 (DEBUG_CONTEXT_MENU, "ExplorerCommand::GetState", this,
              "items=%p, okToBeSlow=%s, state=%p", items, okToBeSlow ? "true" : "false", state);

  *state = ECS_ENABLED;

  return TRACE_RES (S_OK);
}

static std::vector<std::string> getFilePaths(IShellItemArray* items)
{
  std::vector<std::string> filePaths;

  if (items)
    {
      DWORD count = 0;
      if (SUCCEEDED (items->GetCount (&count)))
        {
          for (DWORD i = 0; i < count; ++i)
            {
              IShellItem *item;
              if (SUCCEEDED (items->GetItemAt (i, &item)))
                {
                  PWSTR filePathW = nullptr;
                  if (SUCCEEDED (item->GetDisplayName (SIGDN_FILESYSPATH, &filePathW)))
                    {
                      char *filePath = gpgrt_wchar_to_utf8 (filePathW);
                      ::CoTaskMemFree(filePathW);
                      filePaths.push_back(std::string(filePath));
                      gpgrt_free(filePath);
                    }
                  item->Release();
                }
            }
        }
    }

  return filePaths;
}

IFACEMETHODIMP
ExplorerCommand::Invoke (IShellItemArray* items, IBindCtx* ctx)
{
  TRACE_BEG2 (DEBUG_CONTEXT_MENU, "ExplorerCommand::Invoke", this,
              "items=%p, ctx=%p", items, ctx);

  HWND hwnd = nullptr;
  IUnknown_GetWindow (_site, &hwnd);

  client_t client (hwnd);

  // Obtain selected items from items and start the app or operation.
  client.sign_encrypt (getFilePaths (items));

  return TRACE_RES (S_OK);
}

IFACEMETHODIMP
ExplorerCommand::GetIcon (IShellItemArray *items, PWSTR *icon)
{
  TRACE_BEG2 (DEBUG_CONTEXT_MENU, "ExplorerCommand::GetIcon", this,
              "items=%p, icon=%p", items, icon);

  std::basic_string<TCHAR> iconPath(MAX_PATH + 3, 0);
  const auto len = GetModuleFileName (gpgex_server::instance, iconPath.data(), MAX_PATH);
  if (len == 0)
    {
      return E_FAIL;
    }
  iconPath.resize (len);
  iconPath += ",-1";

  return TRACE_RES (SHStrDup (std::as_const(iconPath).data(), icon));
}

IFACEMETHODIMP
ExplorerCommand::GetToolTip (IShellItemArray *items, PWSTR *tooltip)
{
  TRACE_BEG2 (DEBUG_CONTEXT_MENU, "ExplorerCommand::GetToolTip", this,
              "items=%p, tooltip=%p", items, tooltip);

  return TRACE_RES (SHStrDup (_("Sign and encrypt the selected files with Kleopatra"), tooltip));
}

IFACEMETHODIMP
ExplorerCommand::GetCanonicalName (GUID *canonicalName)
{
  TRACE_BEG1 (DEBUG_CONTEXT_MENU, "ExplorerCommand::GetCanonicalName", this,
              "canonicalName=%p", canonicalName);

  *canonicalName = CLSID_ExplorerCommand;

  return TRACE_RES (S_OK);
}

IFACEMETHODIMP
ExplorerCommand::GetFlags (EXPCMDFLAGS *flags)
{
  TRACE_BEG1 (DEBUG_CONTEXT_MENU, "ExplorerCommand::GetFlags", this,
              "flags=%p", flags);

  *flags = ECF_DEFAULT;

  return TRACE_RES (S_OK);
}

IFACEMETHODIMP
ExplorerCommand::EnumSubCommands (IEnumExplorerCommand **commands)
{
  TRACE_BEG1 (DEBUG_CONTEXT_MENU, "ExplorerCommand::EnumSubCommands", this,
              "commands=%p", commands);

  *commands = nullptr;

  return TRACE_RES (E_NOTIMPL);
}

IFACEMETHODIMP
ExplorerCommand::SetSite (IUnknown *site)
{
  TRACE_BEG1 (DEBUG_CONTEXT_MENU, "ExplorerCommand::SetSite", this,
              "site=%p", site);

  SetInterface (&_site, site);

  return TRACE_RES (S_OK);
}

IFACEMETHODIMP
ExplorerCommand::GetSite (REFIID riid, void **site)
{
#define _TRACE_BEG12(a,b,c,d,e,f) TRACE_BEG12 (a,b,c,d,e,f)
  _TRACE_BEG12 (DEBUG_CONTEXT_MENU, "ExplorerCommand::GetSite", this,
                "riid=" GUID_FMT ", site=%p", GUID_ARG (riid), site);

  *site = NULL;

  return TRACE_RES (_site ? _site->QueryInterface (riid, site) : E_FAIL);
}
