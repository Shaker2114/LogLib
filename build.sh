#!/bin/bash

if [[ -z "$1" ]]; then
  echo "$0 must have at least one command-line argument" >&2
  exit 1
fi

CONFIGURE_PRESET="$1"

if cmake --preset $CONFIGURE_PRESET; then
  if cmake --build --preset build-$CONFIGURE_PRESET; then
    echo "Successfull '$CONFIGURE_PRESET' preset build!"
  else
    echo "'$CONFIGURE_PRESET' preset build failed!" >&2
    exit 1
  fi
else
  echo "'$CONFIGURE_PRESET' preset configuration failed!" >&2
  exit 1
fi
