// getGameReadyStatus @ 000579f0

int getGameReadyStatus(void)

{
  return (int)**(char **)(getGameReadyStatus + DAT_00057a00 + 6);
}

