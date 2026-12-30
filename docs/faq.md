# FAQ

## I want to help

Great!

See [how to contribute](CONTRIBUTING.md).

## Why is City of Thieves not on Steam?

Because of legal issues.
Even though the publisher allows me to use the verbatim text for my games
(as long as these are free),
it is unknown if Steam thinks this is good enough.

## Technical

### What are all those files in the folder `Files`?

The `.txt` files contain the story of 'City Of Thieves'.
These are converted to C++ headers and source files
by the `FilesToFunctions.sh` scripts.
This was needed, because NitroFS (as part of libnds, as part of DevKitPro)
does not support a filesystem on the NDS hardware.
The Nintendo DS version is no longer maintained.
