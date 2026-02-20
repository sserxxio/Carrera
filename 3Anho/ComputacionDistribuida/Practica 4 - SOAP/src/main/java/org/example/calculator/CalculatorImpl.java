package org.example.calculator;

import jakarta.jws.WebService;

import java.util.Arrays;

@WebService(
        endpointInterface = "org.example.calculator.Calculator",
        serviceName = "Calculator"
)
public class CalculatorImpl implements Calculator {
    @Override
    public int sum(int a, int b) {
        return a+b;
    }
    @Override
    public int sub(int a, int b) {
        return a-b;
    }
    @Override
    public int mult(int a, int b) {
        return a*b;
    }
    @Override
    public double div(int a, int b) {
        return (double)a/b;
    }
    @Override
    public int pow(int a) {
        return a*a;
    }
    @Override
    public double sqrt(int a) {return Math.sqrt(a);}
    @Override
    public double ln(int a) {return Math.log(a);}
    @Override
    public int max(int[] nums){
        int a = nums[0];
        for(int i : nums){
            if(a < i){
                a = i;
            }
        }
        return a;
    }
    @Override
    public int min(int[] nums){
        int a = nums[0];
        for(int i : nums){
            if(a > i){
                a = i;
            }
        }
        return a;
    }
    @Override
    public double mean(int[] nums){return (double)Arrays.stream(nums).sum() / nums.length;}
    @Override
    public double median(int[] nums){
        Arrays.sort(nums);
        int n = nums.length;

        if (n % 2 == 0) {
            return (nums[n/2 - 1] + nums[n/2]) / 2.0;
        } else {
            return nums[n/2];
        }
    }
    @Override
    public int trend(int[] nums){
        Arrays.sort(nums);
        int n_actual = nums[0],t_actual = 0;
        int n = nums[0];
        int t = 0;
        for(int i : nums){
            if(n == i){
                t++;
                if(t > t_actual){
                    n_actual = n;
                    t_actual = t;
                }
            }else{
                n = i;
                t = 1;
            }
        }
        return n_actual;
    }
    @Override
    public double dev(int[] nums){
        double media = mean(nums);

        double sumaCuadrados = 0;
        for (double num : nums) {
            sumaCuadrados += Math.pow(num - media, 2);
        }

        double varianza = sumaCuadrados / nums.length;
        return Math.sqrt(varianza);
    }
}
