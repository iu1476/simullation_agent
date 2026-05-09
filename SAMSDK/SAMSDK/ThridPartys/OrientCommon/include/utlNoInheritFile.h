#ifndef utlNoInheritFile_h
#define utlNoInheritFile_h
// Function to mark a file descriptor as non-inheritable by a child process
bool utlNoInheritFile(int fildes);
bool utlNoInheritSocket(int fildes);
#endif
