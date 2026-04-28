/* cl main2.c User32.lib */
#include <Windows.h>
#include <stdio.h>

// GetLastError() == ERROR_SUCCESS;
int main() {
	const char *desktop_name = "MalwareTech_Hidden4";
	HDESK original_desktop = GetThreadDesktop(GetCurrentThreadId());
	HDESK hidden_desktop = CreateDesktopA(desktop_name, NULL, NULL, 0, GENERIC_ALL, NULL);

	SetThreadDesktop(hidden_desktop);
	HANDLE job = CreateJobObjectA(NULL, "desktop_job");

	STARTUPINFOA startup_info = {
		.cb = sizeof startup_info,
		.lpDesktop = desktop_name,
	};
	PROCESS_INFORMATION process_info = {0};

	CreateProcessA(
		"C:\\Program Files\\Cairo Shell\\CairoDesktop.exe",
		NULL, NULL, NULL, FALSE, CREATE_SUSPENDED,
		NULL, NULL, &startup_info, &process_info
	);

	if (process_info.hProcess) {
		AssignProcessToJobObject(job, process_info.hProcess);

		ResumeThread(process_info.hThread);

		CloseHandle(process_info.hProcess);
		CloseHandle(process_info.hThread);
	}

	SwitchDesktop(hidden_desktop);

	{
		int E_key = 0x45;
		MSG msg = {0};
		RegisterHotKey(NULL, 1, MOD_CONTROL | MOD_ALT | MOD_NOREPEAT, E_key);
		while (GetMessage(&msg, NULL, 0, 0) != 0) {
			if (msg.message == WM_HOTKEY) {
				SwitchDesktop(original_desktop);
				break;
			}
		}
	}

	{
		HANDLE IOCP = CreateIoCompletionPort(INVALID_HANDLE_VALUE, NULL, 0, 1);
		JOBOBJECT_ASSOCIATE_COMPLETION_PORT portInfo = {
			.CompletionKey = (PVOID) job,
			.CompletionPort = IOCP,
		};

		SetInformationJobObject(job, JobObjectAssociateCompletionPortInformation, &portInfo, sizeof portInfo);
		TerminateJobObject(job, 0);

		DWORD dwMessageId;
		ULONG_PTR dwKey;
		LPOVERLAPPED lpMessage;

		if (GetQueuedCompletionStatus(IOCP, &dwMessageId, &dwKey, &lpMessage, 3000)) {
			DWORD message = (DWORD)(ULONG_PTR)lpMessage;
			if (message == JOB_OBJECT_MSG_ACTIVE_PROCESS_ZERO) {
				printf("Success: Received MSG_ACTIVE_PROCESS_ZERO.\n");
			}
		} else {
			printf("Warning: IOCP wait timed out (Error 258). Forcing closure.\n");
		}

		CloseHandle(IOCP);
	}

	CloseHandle(job);
	SetThreadDesktop(original_desktop);
	CloseDesktop(hidden_desktop);

	return 0;
}