// #include <stdio.h>
// #include <fcntl.h>
// #include <stdlib.h>
// #include "get_next_line.h"

// int main(void)
// {
//     int     fd1;
//     char    *line;
//     int     runde = 1;

//     // Öffne Datei im Read-Only Modus
//     fd1 = open("test1.txt", O_RDONLY);

//     if (fd1 < 0)
//     {
//         printf("Fehler beim Öffnen der Datei.\n");
//         return (1);
//     }

//     // Lese in einer Schleife, bis NULL zurückgegeben wird
//     while ((line = get_next_line(fd1)) != NULL)
//     {
//         printf("--- RUNDE %d ---\n", runde++);
//         printf("FD 1: %s", line);

//         // WICHTIG: Die zurückgegebene Zeile freigeben!
//         free(line);
//     }

//     printf("--- EOF ERREICHT ---\n");

//     // Schließe den File Descriptor
//     close(fd1);

//     return (0);
// }



// #include <stdio.h>
// #include <stdlib.h>
// #include <unistd.h>
// #include "get_next_line.h"

// int main(void)
// {
//     char    *line;
//     int     lines_read = 1;

//     printf("--- GNL Terminal Test ---\n");
//     printf("Tippe etwas ein und drücke Enter.\n");
//     printf("Drücke Strg+D (EOF), um das Programm zu beenden.\n");
//     printf("-------------------------\n\n");

//     // Lese in einer Endlosschleife, bis get_next_line NULL zurückgibt (EOF oder Error)
//     while (1)
//     {
//         // 0 ist der File Descriptor für Standard Input (Terminal)
//         line = get_next_line(0);

//         // Wenn Strg+D gedrückt wurde oder ein Fehler auftrat
//         if (line == NULL)
//         {
//             printf("\n[EOF erreicht oder Fehler. Beende Programm.]\n");
//             break;
//         }

//         // Zeile ausgeben
//         printf("Zeile %d: %s", lines_read, line);

//         // Speicher freigeben (ganz wichtig, um Memory Leaks zu vermeiden!)
//         free(line);
//         lines_read++;
//     }

//     return (0);
// }



// #include "get_next_line.h"
// #include <fcntl.h>
// #include <stdio.h>

// int main(void)
// {
//     int fd;
//     char *line;

//     // Open an empty file
//     fd = open("empty_file.txt", O_RDONLY);
//     if (fd == -1)
//     {
//         printf("Error opening file\n");
//         return (1);
//     }

//     // Call get_next_line. Because the file is empty, it should return NULL.
//     line = get_next_line(fd);

//     if (line)
//     {
//         printf("Line: %s", line);
//         free(line);
//     }
//     else
//     {
//         printf("Reached EOF. GNL returned NULL.\n");
//     }

//     close(fd);
//     return (0);
// }

#include "get_next_line_bonus.h"
#include <fcntl.h>
#include <stdio.h>

int main(void)
{
	int		fd1, fd2, fd3;
	char	*line1, *line2, *line3;
	int		round = 1;

	// Open three different test files
	fd1 = open("test1.txt", O_RDONLY);
	fd2 = open("test2.txt", O_RDONLY);
	fd3 = open("test3.txt", O_RDONLY);

	if (fd1 < 0 || fd2 < 0 || fd3 < 0)
	{
		printf("Error: Could not open test files.\n");
		return (1);
	}

	// Loop until all files return NULL
	while (1)
	{
		line1 = get_next_line(fd1);
		line2 = get_next_line(fd2);
		line3 = get_next_line(fd3);

		// If all three return NULL, we've reached EOF on all of them
		if (!line1 && !line2 && !line3)
			break;

		printf("--- Round %d ---\n", round++);

		if (line1)
		{
			printf("FD %d: %s", fd1, line1);
			free(line1);
		}
		if (line2)
		{
			printf("FD %d: %s", fd2, line2);
			free(line2);
		}
		if (line3)
		{
			printf("FD %d: %s", fd3, line3);
			free(line3);
		}
		printf("\n");
	}

	// Close the file descriptors
	close(fd1);
	close(fd2);
	close(fd3);

	return (0);
}
