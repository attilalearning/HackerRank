/*
 *	20250814 2PM - 3PM online, HackerRank coding challenge
 *
 *	The problem:
 *	------------
 *
 *	Given a string of small English characters (all lower case only).
 *
 *	A char in the alphabet is normal if it's associated value is 0
 *	and is special if the assoc. value is 1.
 *
 *	Find the longest sub-string in the given string, where there are a
 *	maximum of k normal characters.
 *
 *	Ex:
 *	abcdefghijklmnopqrstuvwxyz
 *	01111001111111111011111111
 *	
 *	k = 2
 *	
 *	The given string is:
 *	giraffe
 *	0100001
 *	
 *	The longest sub-string that contains a maximum
 *	of k = 2 normal characters is 3.
 */
#include <stdio.h>

void	print_alphabet(char *charValues)
{
	int	i;

	i = 'a' - 1;
	while (++i <= 'z')
		printf("%c", i);
	i = 'a' - 1;
	printf("\n");
	while (++i <= 'z')
		printf("%c", charValues[i - (int)'a']);
	printf("\n");
}

void	print_alphabet_str(char *str, char *charValues)
{
	int	i;

	i = -1;
	while (str[++i] != 0)
		printf("%d", i % 10);
	printf("\n");
	i = -1;
	while (str[++i] != 0)
		printf("%c", str[i]);
	printf("\n");
	i = -1;
	while (str[++i] != 0)
		printf("%c", charValues[str[i] - (int)'a']);
	printf("\n");
}

void	print_substr(char *str, int start_idx, int end_idx)
{
	static char	empty_substr[] = "\"\"";
	int			i;

	if (end_idx < 0)
	{
		printf("%s", empty_substr);
		return ;
	}
	i = start_idx;
	while (i <= end_idx && str[i] != 0)
	{
		printf("%c", str[i]);
		i++;
	}
}

int	is_normal_char(char c, char *charValues)
{
	if (charValues[c - 97] == '0')
		return (1);
	return (0);
}

int	countNormalChars(char *str, int s_idx, int e_idx, char *charValues)
{
	int	i;
	int	count;

	count = 0;
	i = s_idx;
	while (i <= e_idx)
	{
		if (is_normal_char(str[i], charValues))
			count++;
		i++;
	}
	return (count);
}

/*
 *	this function will set the s_idx and e_idx values to the 1st longest
 *	substring found (ie. there could be other same length substrings in str,
 *	however, they won't be considered as they are not longer!)
 */
int	getLongestSubstring(char *str, int k, char *charValues,
		int *s_idx, int *e_idx)
{
	int	longest_substr_len;
	int	si;
	int	ei;
	int	normal_chars_count;

	if (k == 0)
	{
		*s_idx = 0;
		*e_idx = -1;
		return (0);
	}
	longest_substr_len = 0;
	*s_idx = 0;
	*e_idx = -1;
	si = 0;
	while (str[si] != 0)
	{
		ei = si + k - 1;
		while (str[ei] != 0)
		{
			normal_chars_count = countNormalChars(str, si, ei, charValues);
			if (normal_chars_count <= k && longest_substr_len < ei - si + 1)
			{
				longest_substr_len = ei - si + 1;
				*s_idx = si;
				*e_idx = ei;
			}
			ei++;
		}
		si++;
	}
	return (longest_substr_len);
}

int	main(void)
{
	//                      abcdefghijklmnopqrstuvwxyz
	char	charValues[] = "01111001111111111011111111";
	char	str[] = "giraffe";
	int		k = 2;
	int		longestSequence;
	int		start_idx;
	int		end_idx;

	longestSequence = getLongestSubstring(str, k, charValues,
		&start_idx, &end_idx);
	print_alphabet(charValues);
	printf("\nString:\n");
	print_alphabet_str(str, charValues);
	printf("\nThe 1st longest substring containing max %d normal chars is:\n",
		k);
	print_substr(str, start_idx, end_idx);
	printf(" (len = %d, longestSequence = %d)\n",
		end_idx - start_idx + 1,
		longestSequence);
	return (0);
}

