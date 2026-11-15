
// ---------------------------------------------------------------------------------------------
// NON-EXACT NATIVE DRAFTS (lane Y3), appended to the owner-draw unit. Behaviour code for the
// native build; never part of an exact build.
// ---------------------------------------------------------------------------------------------

namespace OwnerDraw {
BOOL CALLBACK InitCompactDialogControlsProc(HWND window, LPARAM lparam);
BOOL CALLBACK ClassifyLayoutBand(HWND window, LPARAM lparam);
BOOL CALLBACK SendTransitionCompleteToCustomTextChildProc(HWND window, LPARAM lparam);
bool __fastcall TrySetDialogLayoutBand1(HWND dialog);
bool __fastcall TrySetDialogLayoutBand2(HWND dialog);
void __fastcall PrepareDialogChildControls(HWND dialog, int kind);
}
void __fastcall UpdateControlPosition(HWND dialog, LPARAM lparam);
unsigned char __fastcall FUN_0060C930(HWND dialog);
unsigned char __fastcall FUN_0060CCC0(HWND dialog);
unsigned char __fastcall FUN_0060CDB0(HWND dialog);
void __fastcall Remove_Modeless_Dialog(HWND window);
WideWstring FUN_00603FC0(HWND window, HWND control, WORD low, WORD high);
WideWstring FUN_00603F60(HWND window, HWND control);
WideWstring FUN_00604060(HWND window, HWND control);
extern int DAT_007F5BEC;
namespace OwnerDraw { extern HWND CurrentDialogHwnd; }
namespace Unsorted { extern int WSDialogCount; }

// UI::StandardWndProc, YR 0x00622B50 (1,482 bytes, unmatched in ra2-decomp): the dialog procedure
// every owner-drawn dialog procedure calls first. From gamemd.exe's code (its RA2 counterpart is
// the default dialog procedure 0x005FFB00, native/drafts/005ffb00.cpp): WM_DESTROY drops the
// modeless record and the dialog count and gives the focus back to the main window; WM_PAINT
// paints through OwnerDraw::Paint unless the record skips drawing (+0xBC), then plays a pending
// campaign-menu transition (+0xBE); WM_NCHITTEST feeds the tooltip control (0x695) the text of
// the child under the cursor (0x4E8/0x4E9 requests, else the control's label); WM_DRAWITEM,
// WM_ERASEBKGND, the WM_CTLCOLOR* brushes, 0x497 and 0x4EC as gamemd.exe handles them;
// WM_INITDIALOG prepares, scales, lays out and centres the dialog. The x86 jump table on
// message - 2 (0x006230DC/0x006230F0) is the switch below.
namespace UI {
int __fastcall StandardWndProc(HWND window, UINT message, WPARAM wparam, LPARAM lparam)
{
	switch (message) {
	case WM_DESTROY:
		Remove_Modeless_Dialog(window);
		Unsorted::WSDialogCount--;
		SetFocus(MainWindow);
		return 0;

	case WM_DRAWITEM:
		OwnerDraw::Draw_Item((LPDRAWITEMSTRUCT)lparam);
		return 1;

	case WM_PAINT: {
		OwnerDraw::WinData *data = NULL;
		if (!OwnerDraw::Dialogs.getPointer(window, &data) || data == NULL) {
			return 0;
		}
		if (data->ScrollBar.skipDraw) {
			ValidateRect(window, NULL);
			return 1;
		}
		OwnerDraw::Paint(window);
		data = NULL;
		OwnerDraw::Dialogs.getPointer(window, &data);
		if (data != NULL && data->Dialog.reservedBE[0]) {
			HWND item = GetDlgItem(window, 0x71A);
			if (item != NULL) {
				SendMessage(item, 0x4E2, 0, 0);
			}
			DrawCampaignMenuTransition(window, false);
			data->Dialog.reservedBE[0] = 0;
		}
		ValidateRect(window, NULL);
		return 0;
	}

	case WM_ERASEBKGND:
		return 1;

	case WM_NCHITTEST: {
		HWND tip = GetDlgItem(window, 0x695);
		if (tip == NULL) {
			return 0;
		}
		WORD x = LOWORD(lparam);
		WORD y = HIWORD(lparam);
		RECT rect;
		GetWindowRect(window, &rect);
		POINT point;
		point.x = x - rect.left;
		point.y = y - rect.top;
		WideWstring text;
		HWND child = ChildWindowFromPointEx(window, point, CWP_SKIPINVISIBLE);
		if (child != NULL) {
			text = FUN_00603FC0(window, child, x, y);
			if (wcscmp(text.get(), DAT_00887734) == 0) {
				text = FUN_00603F60(window, child);
				if (wcscmp(text.get(), DAT_00887734) == 0) {
					text = FUN_00604060(window, child);
				}
			}
		}
		SendMessage(tip, 0x4B2, 0, (LPARAM)text.text());
		return 0;
	}

	case WM_INITDIALOG:
		Unsorted::WSDialogCount++;
		if (lparam != 0) {
			int id = *(unsigned short *)lparam;
			UI::RegisterComboDropAndNewEditClasses();
			OwnerDraw::CurrentDialogHwnd = window;
			EnumChildWindows(window, OwnerDraw::SetNeedsControlImage, 1);
			OwnerDraw::SetNeedsControlImage(window, 1);
			EnumChildWindows(window, FUN_0060F320, 1);
			EnumChildWindows(window, OwnerDraw::RegisterChildControlProc, 0);
			OwnerDraw::RegisterChildControlProc(window, 0);
			EnumChildWindows(window, OwnerDraw::SetNeedsControlImage, 0);
			OwnerDraw::SetNeedsControlImage(window, 0);
			Resize_Dialogs(window);
			FUN_0060D2C0(window, id);
		} else {
			OwnerDraw::PrepareDialogChildControls(window, 0);
			Resize_Dialogs(window);
			OwnerDraw::WinData *data = NULL;
			OwnerDraw::Dialogs.getPointer(window, &data);
			if (data != NULL) {
				data->Dialog.DialogID = 0;
			}
		}
		if (!Session.FUN_0069BBE0()) {
			FUN_0060CF00(window);
		}
		FUN_0060CAF0(window);
		FUN_0060C930(window);
		FUN_0060CCC0(window);
		FUN_0060CDB0(window);
		EnumChildWindows(window, OwnerDraw::InitCompactDialogControlsProc, 0);
		if (OwnerDraw::TrySetDialogLayoutBand1(window)) {
			int offset[2] = { DAT_007F5BE0, DAT_007F5BEC };
			UpdateControlPosition(window, (LPARAM)offset);
		} else {
			OwnerDraw::TrySetDialogLayoutBand2(window);
		}
		EnumChildWindows(window, OwnerDraw::ClassifyLayoutBand, 0);
		EnumChildWindows(window, OwnerDraw::ResetControlDrawModeAndTimerProc, 0);
		Center_Window_Within_Window(window);
		SetFocus(window);
		return 0;

	case WM_CTLCOLORMSGBOX:
	case WM_CTLCOLOREDIT:
	case WM_CTLCOLORLISTBOX:
	case WM_CTLCOLORBTN:
	case WM_CTLCOLORDLG:
	case WM_CTLCOLORSCROLLBAR:
	case WM_CTLCOLORSTATIC:
		return (int)(intptr_t)GetStockObject(BLACK_BRUSH);

	case 0x497:
		SendMessage(window, 0x4A9, (WPARAM)window, 1);
		return 0;

	case 0x4EC:
		EnumChildWindows(window, OwnerDraw::SendTransitionCompleteToCustomTextChildProc, 0);
		return 0;
	}
	return 0;
}
}
