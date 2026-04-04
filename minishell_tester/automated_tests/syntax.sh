|
###
| echo hi
###
| |
###
| $
###
| >
###
>
###
>>
###
>>>
###
<
###
<<
###
||
###
|| echo hi
###
> ||
###
&
###
&&
###
# valid for < and >>
> &
###
> &&
###
echo hi <
###
cat    <| ls
###
echo hi | >
###
echo hi | > >>
###
echo hi | < |
###
echo hi |   |
###
echo hi |  "|"
###
# Should this name work ?
cat <minishell.h&ls
###
# Probablement pas besoin ?
|&
