#!/bin/bash

if [[ -z "$1" ]]; then
  echo "$0 must have at least one command-line argument" >&2
  exit 1
fi

CONFIGURE_PRESET="$1"

if cmake --preset "$CONFIGURE_PRESET"; then
  if cmake --build --preset build-"$CONFIGURE_PRESET"; then
    echo "---------------------------------------------"
    echo "Successful '$CONFIGURE_PRESET' preset build!"
  else
    echo "'$CONFIGURE_PRESET' preset build failed!" >&2
    exit 1
  fi
else
  echo "'$CONFIGURE_PRESET' preset configuration failed!" >&2
  exit 1
fi

if [[ $CONFIGURE_PRESET == *_with-tests* ]]; then
  echo -e "\nNow you can run these binaries:\n"                                    \
    "  ./build/$CONFIGURE_PRESET/bin/LogLib-TestApp-2 <file1> [<file2>] <level>\n" \
    "  ./build/$CONFIGURE_PRESET/bin/LogLib-StatApp-3 <ip> <port> <N> <T>\n"       \
    "  ./build/$CONFIGURE_PRESET/bin/LogLib-StatApp-3-sender <ip> <port>\n\n"      \
    "  ./build/$CONFIGURE_PRESET/bin/LogLib-1-testing\n"                           \
    "  or\n"                                                                       \
    "  ctest --test-dir build/$CONFIGURE_PRESET --output-on-failure"
else
  echo -e "\nNow you can run these binaries:\n"                                    \
    "  ./build/$CONFIGURE_PRESET/bin/LogLib-TestApp-2 <file1> [<file2>] <level>\n" \
    "  ./build/$CONFIGURE_PRESET/bin/LogLib-StatApp-3 <ip> <port> <N> <T>\n"       \
    "  ./build/$CONFIGURE_PRESET/bin/LogLib-StatApp-3-sender <ip> <port>"
fi

echo "---------------------------------------------"
