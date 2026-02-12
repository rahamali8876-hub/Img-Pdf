// #define WIN32_LEAN_AND_MEAN
// #include <windows.h>
// #include <commdlg.h>

// #include "gui.h"
// #include "app.h"

// #define ID_BTN_ADD 101
// #define ID_BTN_BUILD 102
// #define ID_LIST_IMAGES 103
// #define ID_STATUS 104

// static HWND hList;
// static HWND hStatus;

// static void add_images(HWND hwnd)
// {
//     OPENFILENAME ofn = {0};
//     char files[4096] = {0};

//     ofn.lStructSize = sizeof(ofn);
//     ofn.hwndOwner = hwnd;
//     ofn.lpstrFilter = "JPEG Files (*.jpg)\0*.jpg\0All Files\0*.*\0";
//     ofn.lpstrFile = files;
//     ofn.nMaxFile = sizeof(files);
//     ofn.Flags = OFN_ALLOWMULTISELECT | OFN_EXPLORER;

//     if (!GetOpenFileName(&ofn))
//         return;

//     char *p = files + lstrlen(files) + 1;
//     if (*p == '\0')
//     {
//         SendMessage(hList, LB_ADDSTRING, 0, (LPARAM)files);
//     }
//     else
//     {
//         char base[MAX_PATH];
//         lstrcpy(base, files);
//         while (*p)
//         {
//             char full[MAX_PATH];
//             wsprintf(full, "%s\\%s", base, p);
//             SendMessage(hList, LB_ADDSTRING, 0, (LPARAM)full);
//             p += lstrlen(p) + 1;
//         }
//     }
// }

// static void build_pdf(HWND hwnd)
// {
//     int count = SendMessage(hList, LB_GETCOUNT, 0, 0);
//     if (count == 0)
//     {
//         SetWindowText(hStatus, "No images selected");
//         return;
//     }

//     char **images = malloc(sizeof(char *) * count);
//     for (int i = 0; i < count; i++)
//     {
//         char buf[MAX_PATH];
//         SendMessage(hList, LB_GETTEXT, i, (LPARAM)buf);
//         images[i] = _strdup(buf);
//     }

//     OPENFILENAME ofn = {0};
//     char out[MAX_PATH] = "output.pdf";

//     ofn.lStructSize = sizeof(ofn);
//     ofn.hwndOwner = hwnd;
//     ofn.lpstrFilter = "PDF Files (*.pdf)\0*.pdf\0";
//     ofn.lpstrFile = out;
//     ofn.nMaxFile = MAX_PATH;
//     ofn.Flags = OFN_EXPLORER;

//     if (!GetSaveFileName(&ofn))
//         return;

//     img2pdf_job_t job = {
//         .images = (const char **)images,
//         .image_count = count,
//         .output_pdf = out,
//         .title = "img2pdf",
//         .author = "Win32 GUI"};

//     int rc = app_run_job(&job);
//     SetWindowText(hStatus, rc == 0 ? "PDF created successfully" : "PDF creation failed");

//     for (int i = 0; i < count; i++)
//         free(images[i]);
//     free(images);
// }

// static LRESULT CALLBACK wndproc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
// {
//     switch (msg)
//     {
//     case WM_COMMAND:
//         switch (LOWORD(wParam))
//         {
//         case ID_BTN_ADD:
//             add_images(hwnd);
//             break;
//         case ID_BTN_BUILD:
//             build_pdf(hwnd);
//             break;
//         }
//         break;

//     case WM_DESTROY:
//         PostQuitMessage(0);
//         break;
//     }
//     return DefWindowProc(hwnd, msg, wParam, lParam);
// }

// int gui_run(void)
// {
//     HINSTANCE hInst = GetModuleHandle(NULL);

//     WNDCLASS wc = {0};
//     wc.lpfnWndProc = wndproc;
//     wc.hInstance = hInst;
//     wc.lpszClassName = "img2pdf_gui";

//     RegisterClass(&wc);

//     HWND hwnd = CreateWindow(
//         wc.lpszClassName,
//         "img2pdf – Native Win32",
//         WS_OVERLAPPEDWINDOW,
//         CW_USEDEFAULT, CW_USEDEFAULT,
//         500, 400,
//         NULL, NULL, hInst, NULL);

//     CreateWindow("BUTTON", "Add Images",
//                  WS_CHILD | WS_VISIBLE,
//                  10, 10, 120, 30,
//                  hwnd, (HMENU)ID_BTN_ADD, hInst, NULL);

//     CreateWindow("BUTTON", "Build PDF",
//                  WS_CHILD | WS_VISIBLE,
//                  140, 10, 120, 30,
//                  hwnd, (HMENU)ID_BTN_BUILD, hInst, NULL);

//     hList = CreateWindow("LISTBOX", "",
//                          WS_CHILD | WS_VISIBLE | WS_BORDER | LBS_STANDARD,
//                          10, 50, 460, 250,
//                          hwnd, (HMENU)ID_LIST_IMAGES, hInst, NULL);

//     hStatus = CreateWindow("STATIC", "Ready",
//                            WS_CHILD | WS_VISIBLE,
//                            10, 320, 460, 20,
//                            hwnd, (HMENU)ID_STATUS, hInst, NULL);

//     ShowWindow(hwnd, SW_SHOW);

//     MSG msg;
//     while (GetMessage(&msg, NULL, 0, 0))
//     {
//         TranslateMessage(&msg);
//         DispatchMessage(&msg);
//     }
//     return 0;
// }



// img2pdf/src/gui/gui_win32.c

#include <windows.h>
#include <commdlg.h>
#include "img2pdf/img2pdf.h"

static img2pdf_ctx *g_ctx;

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM w, LPARAM l)
{
    switch (msg)
    {
    case WM_CREATE:
        g_ctx = img2pdf_create();
        break;

    case WM_COMMAND:
        switch (LOWORD(w))
        {
        case 1: /* Add Images */
        {
            OPENFILENAME ofn = {0};
            char files[4096] = {0};

            ofn.lStructSize = sizeof(ofn);
            ofn.lpstrFilter =
                "Images\0*.jpg;*.jpeg;*.png;*.tif;*.tiff\0";
            ofn.lpstrFile = files;
            ofn.nMaxFile = sizeof(files);
            ofn.Flags = OFN_ALLOWMULTISELECT | OFN_EXPLORER;

            if (GetOpenFileName(&ofn))
            {
                char *p = files;
                while (*p)
                {
                    img2pdf_add_image(g_ctx, p);
                    p += strlen(p) + 1;
                }
            }
        }
        break;

        case 2: /* Build PDF */
            img2pdf_write(g_ctx, "output.pdf");
            MessageBox(hwnd, "PDF Created", "Success", MB_OK);
            img2pdf_reset(g_ctx);
            break;
        }
        break;

    case WM_DESTROY:
        img2pdf_destroy(g_ctx);
        PostQuitMessage(0);
        break;
    }
    return DefWindowProc(hwnd, msg, w, l);
}

static void gui_progress_cb(
    void *hwnd_ptr,
    img2pdf_phase_t phase,
    int cur,
    int total,
    const char *msg)
{
    HWND hwnd = (HWND)hwnd_ptr;

    PostMessage(hwnd, WM_USER + 1,
                (WPARAM)((cur * 100) / (total ? total : 1)),
                (LPARAM)msg);
}
