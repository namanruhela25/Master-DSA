class Solution {
    public int convert(char ch) {
        switch(ch) {
            case 'I':return 1;
            case 'V': return 5;
            case 'X': return 10;
            case 'L': return 50;
            case 'C': return 100;
            case 'D': return 500;
            case 'M': return 1000;
            default: return 0;
        }
    }

    public int romanToInt(String s) {
        int num = 0;
        for(int i=0;i<s.length();i++) {
            // XIV 
            int first = convert(s.charAt(i));
            int second = (i < s.length()- 1) ? convert(s.charAt(i+1)) : 0;

            System.out.println(first + " " + second);
            if(first < second) {
                num = num + (second - first);
                i++;
            } else{
                num = num + first;
            }
            System.out.println("Number created : " + num);
        } 
        return num;
    }
}