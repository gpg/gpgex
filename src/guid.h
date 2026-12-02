/* guid.h - Defines the CLSID of the explorer command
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

// This header does explicitly NOT have a guard against multiple inclusion!
// See documentation of DEFINE_GUID for the reasons.

// include guiddef.h with INITGUID defined so that DEFINE_GUID defines the
// variables as EXTERN "C"
#ifndef INITGUID
#define INITGUID
#include <guiddef.h>
#undef INITGUID
#else
#include <guiddef.h>
#endif


/* We need our own COM class, because the COM class identifier (an
   UUID) is what is used to register the server component with the
   Windows Explorer Shell.  The shell will then reference the
   extension by this CLSID.  */
DEFINE_GUID(CLSID_ExplorerCommand, 0x8bd262a6, 0xe7ae, 0x4361,
            0x97, 0xa9, 0x0b, 0x57, 0xaf, 0xf9, 0x2c, 0x62);
