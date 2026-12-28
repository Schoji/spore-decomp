// 0x0091f780 is NOT a function: it is the __except filter (returns 1) and the handler of ReportWriter::WriteMemoryView, 0x0091f520.
// Below: WriteMemoryView, whose object code equals retail over all 665 bytes (0x0091f520..0x0091f7b8, f6's mv.py with the size set to 665).
// Target: src/game/UTFSpore_Win32/ReportWriter.cpp, in place of its "// @ 0x0091f520" region. Flags: /O2 /MD /Gy /EHsc /TP /GS-
// Also: the file's helper CStrLen is then unused and can go. check.py still says NO MATCH: the fingerprints cut the function into 608 + 57 bytes.
// @ 0x0091f520
bool EA::Debug::ReportWriter::WriteMemoryView(unsigned char const * base, unsigned int len, unsigned char const * mark, char const * label)
{
    __try {
        if (g_pageSize == 0) {
            SYSTEM_INFO2 si;
            GetSystemInfo((SYSTEM_INFO*)&si);
            g_pageSize = si.dwPageSize;
        }
        int lineNo = 0;
        const unsigned labelLen = label ? strlen(label) : 0;
        const uint8_t* line = (const uint8_t*)((unsigned)base & 0xfffffff0);
        bool readable = true;
        int pageLeft = 0;
        while (line < base + len) {
            // "AAAAAAAA |" + 16 x ("<xx") + " | " + 16 ASCII + " |\r\n"
            char buf[0x52];
            sprintf(buf, "%08x |", (unsigned)line);
            for (const uint8_t* q = line; q < line + 0x10; ++q) {
                if (pageLeft == 0) {
                    MEMORY_BASIC_INFORMATION mbi;
                    if (VirtualQuery(q, &mbi, sizeof(mbi)))
                        readable = (mbi.State == 0x1000 && (mbi.Protect & 0x66)) ? 1 : 0;
                    else
                        readable = false;
                    pageLeft = g_pageSize - ((unsigned)q % g_pageSize);
                }
                if (q >= base && q < base + len) {
                    char arrow;
                    if (q == mark)
                        arrow = '<';
                    else
                        arrow = (q == mark + 1) ? '>' : ' ';
                    if (readable) {
                        sprintf(buf + 10 + (q - line) * 3, "%c%02x", arrow, *q);
                        buf[61 + (q - line)] = isprint(*q) ? *q : '.';
                    } else {
                        sprintf(buf + 10 + (q - line) * 3, "%c??", arrow);
                        buf[61 + (q - line)] = '?';
                    }
                } else {
                    sprintf(buf + 10 + (q - line) * 3, "    ");
                    buf[61 + (q - line)] = ' ';
                }
                --pageLeft;
            }
            memcpy(buf + 58, " | ", 3);
            memcpy(buf + 77, " |\r\n", 5);
            if (label) {
                if (lineNo == 0) {
                    WriteText(label, 0);
                } else {
                    for (unsigned i = 0; i < labelLen; i++)
                        Write(" ", 1);
                }
            }
            WriteText(buf, 0);
            line += 0x10;
            ++lineNo;
        }
    } __except (1) {
        WriteText("Memory view write failed due to an exception.\r\n", 0);
    }
    return true;
}
