#include <iostream>
using namespace std;

// Cross-platform child process demo
// - On Unix: uses fork() + execvp("ls", ...)
// - On Windows: uses CreateProcess to run "cmd.exe /C dir"

#ifdef _WIN32
#include <windows.h>
#include <vector>
#include <string>

int main()
{
    DWORD parentPid = GetCurrentProcessId();
    cout << "Program started (Parent PID: " << parentPid << ")\n";

    const int N = 3; // Number of child processes
    vector<PROCESS_INFORMATION> children;
    children.reserve(N);

    for (int i = 0; i < N; ++i)
    {
        STARTUPINFO si;
        ZeroMemory(&si, sizeof(si));
        si.cb = sizeof(si);
        PROCESS_INFORMATION pi;
        ZeroMemory(&pi, sizeof(pi));

        // Command to run: run the shell and execute dir
        // We use cmd.exe /C dir to approximate `ls -l` on Windows
        string cmd = "cmd.exe /C dir";

        cout << "\nChild Process " << i + 1 << " created." << endl;
        cout << "   Parent PID: " << parentPid << endl;

        BOOL ok = CreateProcess(
            NULL,
            &cmd[0], // command line (writable char* allowed)
            NULL,
            NULL,
            FALSE,
            0,
            NULL,
            NULL,
            &si,
            &pi);

        if (!ok)
        {
            cerr << " CreateProcess failed for child " << i + 1 << " (error " << GetLastError() << ")\n";
        }
        else
        {
            cout << "   Child PID: " << pi.dwProcessId << endl;
            children.push_back(pi);
        }
    }

    cout << "\n Parent waiting for all children to finish...\n";

    for (size_t i = 0; i < children.size(); ++i)
    {
        DWORD waitRes = WaitForSingleObject(children[i].hProcess, INFINITE);
        DWORD exitCode = 0;
        if (GetExitCodeProcess(children[i].hProcess, &exitCode))
        {
            cout << "Child " << i + 1 << " (PID " << children[i].dwProcessId
                 << ") exited with code " << exitCode << endl;
        }
        else
        {
            cout << " Child " << i + 1 << " (PID " << children[i].dwProcessId
                 << ") terminated abnormally." << endl;
        }

        CloseHandle(children[i].hProcess);
        CloseHandle(children[i].hThread);
    }

    cout << "\nAll children finished. Parent (PID: " << parentPid << ") exiting.\n";
    return 0;
}

#else // POSIX

#include <unistd.h>   // for fork(), execvp()
#include <sys/wait.h> // for waitpid()
#include <cstdlib>    // for exit()

int main()
{
    cout << "Program started (Parent PID: " << getpid() << ")\n";

    const int N = 3; // Number of child processes you want
    pid_t pids[N];   // To store child PIDs

    for (int i = 0; i < N; ++i)
    {
        pid_t pid = fork();

        if (pid < 0)
        {
            cerr << " fork() failed at iteration " << i << endl;
            exit(1);
        }
        else if (pid == 0)
        {
            // ============================
            // 🔸 CHILD PROCESS SECTION
            // ============================
            cout << "\nChild Process " << i + 1 << " created.\n";
            cout << "   Child PID: " << getpid() << endl;
            cout << "   Parent PID: " << getppid() << endl;

            // Prepare command for execvp()
            char *args[] = {(char *)"ls", (char *)"-l", NULL};

            cout << "   Child " << i + 1 << " is executing 'ls -l'...\n";
            execvp("ls", args);

            // If execvp fails
            perror("execvp failed");
            exit(1);
        }
        else
        {
            // Parent process
            pids[i] = pid;
            cout << " Parent (PID: " << getpid() << ") created Child "
                 << i + 1 << " with PID " << pid << endl;
        }
    }

    // ============================
    // 🔹 PARENT WAITS FOR ALL CHILDREN
    // ============================
    cout << "\n Parent waiting for all children to finish...\n";

    for (int i = 0; i < N; ++i)
    {
        int status;
        waitpid(pids[i], &status, 0);

        if (WIFEXITED(status))
        {
            cout << "Child " << i + 1 << " (PID " << pids[i]
                 << ") exited with code " << WEXITSTATUS(status) << endl;
        }
        else
        {
            cout << " Child " << i + 1 << " (PID " << pids[i]
                 << ") terminated abnormally." << endl;
        }
    }

    cout << "\nAll children finished. Parent (PID: " << getpid() << ") exiting.\n";
    return 0;
}

#endif