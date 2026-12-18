/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 */

#include "tc_catch2.h"
#include "Common.h"
#include "DB2Meta.h"

TEST_CASE("DB2Meta computes loaded sizes and offsets for synthetic arrays")
{
    DB2MetaField const fields[] = {
        { FT_BYTE, 3, true }, { FT_SHORT, 2, true },
        { FT_INT, 1, true }, { FT_STRING_NOT_LOCALIZED, 2, false },
        { FT_LONG, 1, true }
    };
    DB2Meta const meta = { 0, 2, 4, 5, 5, 0, fields };

    REQUIRE(meta.HasIndexFieldInData());
    REQUIRE(meta.GetRecordSize() == 3 + 4 + 4 + 2 * sizeof(char*) + 8);
    REQUIRE(meta.GetIndexFieldOffset() == 7);
    REQUIRE(meta.GetParentIndexFieldOffset() == 11 + 2 * sizeof(char*));
    REQUIRE(meta.GetDbIndexField() == 5);
    REQUIRE(meta.GetDbFieldCount() == 9);
    REQUIRE(meta.IsSignedField(0));
    REQUIRE(meta.IsSignedField(1));
    REQUIRE_FALSE(meta.IsSignedField(2));
    REQUIRE_FALSE(meta.IsSignedField(3));
    REQUIRE_FALSE(meta.IsSignedField(4));
}

TEST_CASE("DB2Meta accounts for appended IDs and synthetic parent widths")
{
    DB2MetaField const fields[] = {
        { FT_STRING, 1, true }, { FT_FLOAT, 2, true },
        { FT_BYTE, 2, true }, { FT_INT, 1, true }
    };
    // The parent is absent from the file and occupies four bytes per element.
    DB2Meta const meta = { 0, 3, 2, 4, 2, 0, fields };
    REQUIRE(meta.GetRecordSize() == sizeof(LocalizedString) + 8 + 8 + 4);
    REQUIRE(meta.GetIndexFieldOffset() == sizeof(LocalizedString) + 8 + 8);
    REQUIRE(meta.GetParentIndexFieldOffset() == sizeof(LocalizedString) + 8);
    REQUIRE_FALSE(meta.IsSignedField(0));
    REQUIRE_FALSE(meta.IsSignedField(1));
    REQUIRE_FALSE(meta.IsSignedField(2));
    REQUIRE_FALSE(meta.IsSignedField(3));

    DB2Meta const appended = { 0, -1, 2, 4, 2, 0, fields };
    REQUIRE_FALSE(appended.HasIndexFieldInData());
    REQUIRE(appended.GetIndexField() == 0);
    REQUIRE(appended.GetIndexFieldOffset() == 0);
    REQUIRE(appended.GetRecordSize() == sizeof(LocalizedString) + 8 + 8 + 4 + 4);
    REQUIRE(appended.GetParentIndexFieldOffset() == 4 + sizeof(LocalizedString) + 8);
    REQUIRE(appended.GetDbIndexField() == 0);
    REQUIRE(appended.GetDbFieldCount() == 7);
    REQUIRE(appended.IsSignedField(3));
}
