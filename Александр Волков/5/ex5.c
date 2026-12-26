#include <windows.h>
#include <stdio.h>
#include <wchar.h>
#include <time.h>
#include <fcntl.h>
#include <io.h>

#define MAX_FILES 500

typedef struct {
    wchar_t name[MAX_PATH];
    unsigned long long size;
} File;

int before(File a, File b, int order)
{
    if (order == 1) {
        return a.size < b.size;
    }
    return a.size > b.size;
}

void insertion_sort(File files[], int count, int order)
{
    for (int i = 1; i < count; i++) {
        File current = files[i];
        int j = i;

        while (j > 0 && before(current, files[j - 1], order)) {
            files[j] = files[j - 1];
            j--;
        }

        files[j] = current;
    }
}

void selection_sort(File files[], int count, int order)
{
    for (int i = 0; i < count - 1; i++) {
        int best = i;

        for (int j = i + 1; j < count; j++) {
            if (before(files[j], files[best], order)) {
                best = j;
            }
        }

        File temp = files[i];
        files[i] = files[best];
        files[best] = temp;
    }
}

int main(void)
{
    _setmode(_fileno(stdin), _O_U16TEXT);
    _setmode(_fileno(stdout), _O_U16TEXT);

    wprintf(L"Platform: Windows (MSVC compiler; WinAPI required).\n");

    wchar_t path[MAX_PATH];
    wchar_t pattern[MAX_PATH + 2];
    WIN32_FIND_DATAW data;
    static File original[MAX_FILES];
    static File files[MAX_FILES];
    int count = 0;

    wprintf(L"Enter directory path: ");
    if (fgetws(path, MAX_PATH, stdin) == NULL) {
        return 1;
    }

    size_t length = wcscspn(path, L"\r\n");
    path[length] = L'\0';

    if (length == 0) {
        wprintf(L"No directory entered.\n");
        return 1;
    }

    if (path[length - 1] == L'\\' || path[length - 1] == L'/') {
        swprintf(pattern, MAX_PATH + 2, L"%ls*", path);
    } else {
        swprintf(pattern, MAX_PATH + 2, L"%ls\\*", path);
    }

    HANDLE search = FindFirstFileW(pattern, &data);

    if (search == INVALID_HANDLE_VALUE) {
        wprintf(L"Cannot open the directory or it is empty.\n");
        return 1;
    }

    do {
        if (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            continue;
        }

        if (count == MAX_FILES) {
            wprintf(L"Only the first %d files will be shown.\n", MAX_FILES);
            break;
        }

        wcscpy(original[count].name, data.cFileName);
        original[count].size =
            ((unsigned long long)data.nFileSizeHigh << 32) + data.nFileSizeLow;

        count++;
    } while (FindNextFileW(search, &data));

    FindClose(search);

    if (count == 0) {
        wprintf(L"No files found.\n");
        return 0;
    }

    while (1) {
        int method;
        int order;

        wprintf(L"\n1 - Insertion sort\n2 - Selection sort\n0 - Exit\n");
        wprintf(L"Choose a method: ");

        if (wscanf(L"%d", &method) != 1 || method == 0) {
            break;
        }
        if (method != 1 && method != 2) {
            wprintf(L"Invalid method.\n");
            continue;
        }

        wprintf(L"Choose order (1 - ascending, 2 - descending): ");
        if (wscanf(L"%d", &order) != 1) {
            break;
        }
        if (order != 1 && order != 2) {
            wprintf(L"Invalid order.\n");
            continue;
        }

        for (int i = 0; i < count; i++) {
            files[i] = original[i];
        }

        clock_t start = clock();

        if (method == 1) {
            insertion_sort(files, count, order);
        } else {
            selection_sort(files, count, order);
        }

        clock_t end = clock();

        for (int i = 0; i < count; i++) {
            wprintf(L"%ls - %llu bytes\n", files[i].name, files[i].size);
        }

        double time_ms = (double)(end - start) * 1000.0 / CLOCKS_PER_SEC;
        wprintf(L"Sorting time: %.3f ms\n", time_ms);
    }

    return 0;
}
