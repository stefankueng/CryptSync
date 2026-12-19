#include "stdafx.h"

#include "../src/FolderSync.h"

#pragma warning(disable: 4566) // character represented by ... cannot be represented in the current code page

TEST(NameEncryption, decrypt_old_encryption)
{
    auto decryptedFilename = CFolderSync::GetDecryptedFilename(L"77fd5c174b90a159d0e7b9fa2e.7z", L"password", true, false, true, false);
    EXPECT_EQ(decryptedFilename, L"filename.txt");
}

TEST(NameEncryption, encrypt_old_encryption)
{
    auto decryptedFilename = CFolderSync::GetEncryptedFilename(L"filename.txt", L"password", true, false, true, false);
    EXPECT_EQ(decryptedFilename, L"77fd5c174b90a159d0e7b9fa2e.7z");
}

TEST(NameEncryption, decrypt_new_encryption)
{
    auto decryptedFilename = CFolderSync::GetDecryptedFilename(L"板浜慴殐樕槐湻槺䀮.7z", L"password", true, true, true, false);
    EXPECT_EQ(decryptedFilename, L"filename.txt");
}

TEST(NameEncryption, decrypt_new_encryption2)
{
    auto decryptedFilename = CFolderSync::GetDecryptedFilename(L"板浜慴殐樕槐湻槺䀮.7z", L"password", true, true, true, false);
    EXPECT_EQ(decryptedFilename, L"filename.txt");
}

TEST(NameEncryption, encrypt_new_encryption)
{
    auto encryptedFilename = CFolderSync::GetEncryptedFilename(L"filenam.txt", L"password", true, true, true, false);
    EXPECT_EQ(encryptedFilename, L"板浜慴殐樕榛毛时.7z");
}

TEST(NameEncryption, encrypt_new_encryption2)
{
    auto encryptedFilename = CFolderSync::GetEncryptedFilename(L"filenam.txt", L"password", true, true, true, false);
    EXPECT_EQ(encryptedFilename, L"板浜慴殐樕榛毛时.7z");
}

TEST(TimestampComparison, subMillisecondDifferenceIsEqual)
{
    FILETIME left  = {10000000, 0};
    FILETIME right = left;
    right.dwLowDateTime -= 8895;

    EXPECT_EQ(CFolderSync::CompareFileTimes(left, right, false), 0);
}

TEST(TimestampComparison, FATToleranceIsExactlyTwoSeconds)
{
    FILETIME baseline = {10000000, 0};
    FILETIME atTwoSeconds = baseline;
    atTwoSeconds.dwLowDateTime += 20000000;

    EXPECT_EQ(CFolderSync::CompareFileTimes(baseline, atTwoSeconds, true), 0);

    atTwoSeconds.dwLowDateTime++;
    EXPECT_NE(CFolderSync::CompareFileTimes(baseline, atTwoSeconds, true), 0);
}

TEST(TimestampComparison, oneMillisecondToleranceWithoutWorkaround)
{
    FILETIME baseline = {10000000, 0};
    FILETIME atOneMillisecond = baseline;
    atOneMillisecond.dwLowDateTime += 10000;

    EXPECT_EQ(CFolderSync::CompareFileTimes(baseline, atOneMillisecond, false), 0);

    atOneMillisecond.dwLowDateTime++;
    EXPECT_NE(CFolderSync::CompareFileTimes(baseline, atOneMillisecond, false), 0);
}
