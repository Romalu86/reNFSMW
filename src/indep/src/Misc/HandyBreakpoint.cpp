// Separate original own procedures and separate independently named callers.
// Both complete PC release bodies consist of RET; adjacency is not identity.
// PC00667640; InitializeEverything calls original FirstBreakpoint.
void FirstBreakpoint()
{
}

// PC00667650; MainLoop calls original MainLoopBreakpoint.
void MainLoopBreakpoint()
{
}
