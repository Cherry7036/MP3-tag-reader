//Documentation
/*
Name                    : A Venkata Sai Charan
student id              : 26015_253
batch id                : 26015c
start Date              : 10/09/2026
end date                : 24/09/2026


 * ================================================================
 *                     MP3 TAG READER & EDITOR
 * ================================================================
 * Description  :
 * This file contains the main control section of the MP3 Tag Reader
 * and Editor application. It provides a command-line interface (CLI)
 * through which the user can inspect and modify ID3v2 metadata tags
 * embedded within MP3 audio files.
 *
 * The application allows the user to:
 *
 *   1. View ID3 version and metadata tags (-v flag)
 *   2. Edit Title tag - TIT2 (-e -t)
 *   3. Edit Year tag - TYER (-e -y)
 *   4. Edit Artist tag - TPE1 (-e -a)
 *   5. Edit Album tag - TALB (-e -A)
 *   6. Edit Genre/Content tag - TCON (-e -g)
 *   7. Edit Comments tag - COMM (-e -c)
 *
 * Program Flow :
 * The program parses command-line arguments (argc and argv) upon
 * execution to determine whether to run in view mode (-v) or edit
 * mode (-e). It validates the input arguments and file extension,
 * dispatches execution to the appropriate tag reader or editor
 * module, and prints usage instructions if invalid flags or
 * argument counts are provided.
 *
 * Input Handling :
 * Command-line argument counts and flags are verified before
 * processing. File extensions are checked to ensure only valid
 * '.mp3' files are processed, and error messages are displayed if
 * files cannot be opened or lack an ID3 header.
 *
 * Data Management :
 * ID3v2 headers and individual frames (TIT2, TYER, TPE1, TALB,
 * TCON, COMM) are parsed sequentially using dynamic memory
 * allocation. Frame sizes stored in big-endian byte format are
 * converted to little-endian integers for reading, and converted back
 * to big-endian format when writing updated tag sizes.
 */


#include<stdio.h>
#include<string.h>
#include "view.h"
#include "edit.h"

/*
 * Main function - Entry point for the program
 * Argc: Number of command-line arguments
 * Argv: Array of command-line arguments
 * Returns: 0 on success, 1 on error
 * 
 * Usage:
 *   -v flag: View MP3 tags
 *   -e flag: Edit MP3 tags (requires option, value, and filename)
 */
int main(int argc,char *argv[]){

    // Handle view mode: -v flag with 2 arguments (program name and filename)
    if(argc==3){

        if(strcmp(argv[1],"-v")==0){

            // Validate that the file is an MP3 file
            if(validate_view_arg(argv)==1){
                printf("Invalid Input\n");
                return 1;
            }
            // Read and display all ID3 tags from the MP3 file
            view_tag_reader(argv[2]);
        }
        else{
            printf("Use This Command To View Content :\n");
            printf("./a.out -v sample.mp3\n\n");
        }

    }
    // Handle edit mode: -e flag with 4 arguments (program, flag, option, value, filename)
    else if(argc==5){

        if(strcmp(argv[1],"-e")==0){
            // Validate edit arguments
            if(validate_edit_arg(argv)==1){
                printf("Invalid Input\n");
                return 1;
            }
            // Edit the specified ID3 tag with the new value
            edit_tag(argv[2],argv[3],argv[4]);
        }
        else{
            printf("Use : ./a.out -e <tag option> <new name> sample.mp3");
        }

    }
    else{
        printf("\nUse This commands : \n");
        printf("For Displaying Content :\n");
        printf("./a.out -v sample.mp3\n\n");
        printf("For Edit :\n");
        printf("./a.out -e -t \"Enter_title\" sample.mp3\n");
        printf("./a.out -e -y \"Enter_year\" sample.mp3\n");
        printf("./a.out -e -a \"Enter_artist\" sample.mp3\n");
        printf("./a.out -e -A \"Enter_album\" sample.mp3\n");
        printf("./a.out -e -g \"Enter_content\" sample.mp3\n");
        printf("./a.out -e -c \"Enter_comments\" sample.mp3\n");
    }
    
    return 0;
}