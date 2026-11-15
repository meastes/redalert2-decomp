
// ---------------------------------------------------------------------------------------------
// Native glue (lane Y2), appended to the wwmous unit: WinMain (native/yr/glue/startup_winmain.inc)
// makes the mouse here, where gamemd.exe's WWMouseClass (wwmous.h) is the one in scope.
// 0x006BDEF9: new WWMouseClass(VisibleSurface, MainWindow), then its Hide_Mouse (slot 3).
// ---------------------------------------------------------------------------------------------
struct VirtualObject;

VirtualObject *yr_new_wwmouse(DSurface *surface, HWND window)
{
	return (VirtualObject *)new WWMouseClass(surface, window);
}

void yr_wwmouse_hide(VirtualObject *mouse)
{
	((WWMouseClass *)mouse)->Hide_Mouse();
}
