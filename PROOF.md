# A binary upper certificate with unrestricted letter prices

For independent uniform binary strings of length n, let γ₂ be the limiting expected length of the longest common subsequence divided by n. The strict candidate is **γ₂ < 0.816709446515715**. The two integer passes use a replacement signed table constructed from the published entries. They require neither feasibility at a previous set of parameters nor a reported slack. This proof adapts Xu’s four-response test to a positive price for each of two choices at each of 128 histories. The scale x is absorbed into the prices.

## Finite test

Prepend eight zeros to each prefix. Keep the last eight letters of each string with the corresponding increments of the LCS table on its outer edge. An arm stores two bits per cell, letter times two plus increment, newest cell in the least significant pair. Write S=(A,B), σS=(B,A). Simultaneous complement normalizes the first arm’s newest bit to zero. The table key is 65536 A + B after normalization. Swapping requires a fresh normalization. The sorted key list is rebuilt by growing squares with arbitrary binary input increments. Only seed inclusion and closure under swap and all four row extensions matter. Both programs check these facts directly, so the particular procedure generating the key list need not be trusted for coverage.

Let X⁻ and Y⁻ drop the last eight symbols of the padded X and Y. Define the two response masks by

    m(v) = L(X⁻,Yv) - L(X⁻,Y)
    n(v) = L(Xv,Y⁻) - L(X,Y⁻).

A bit lies in {0,1} by the one-letter Lipschitz bound. For an extension of X by u, the remote input is n(u). Scan B oldest first. For old increment b, letter v and incoming c, let h=max(b,c,[u=v]). The new bit is h-c and the outgoing carry h-b, by the LCS recurrence. Prepend the pair (u,final carry Δ) to A in newest-first order and delete its oldest pair (a,e). Call the new pair of arms T. The response belonging to X becomes m'(v)=(1-e)max(m(v),[a=v]) by the same recurrence at X⁻ extended by a. No updated n is needed. The other direction exchanges roles. In the file, the response index is the response on the arm’s newest letter plus twice that on the opposite letter, including after a change of newest bit.

The history i is the seven indicators that each preceding letter differs from the newest, nearest bit first. Take p(i,0) for a repeat and p(i,1) for a switch. The first integer in prices.txt is y and the following 128 rows contain the final prices in history order. All entries have common denominator 10^16. Let P denote a signed table entry. For each key and all sixteen pairs of masks test

    H = P(S,m) + P(σS,n) ≥ 1
    Q(S,m,n) = (1/2) sum_u p(i,[u differs from newest]) y^Δ P(T,m')
    H ≥ Q(S,m,n) + Q(σS,n,m).

All responses are tested, including ones that may never occur. Terms keep their signs. The seed consists of two all-zero words with all increments one.

## From the check to the limiting bound

Use the random weight M at prefixes i,j equal to y raised to the padded score times the product of actual letter prices on both words, starting from the pads. For X and Y respectively set F and G to the expectations of M times the first and second terms in H. Conditional on the complete prefixes, the fresh bits are fair. Substitution of their actual responses gives

    F(i+1,j) + G(i,j+1) ≤ F(i,j) + G(i,j)
    E M(i,j) ≤ F(i,j) + G(i,j).

Sum over the whole layer i+j=s. The only missing terms at s+1 are F(0,s+1) and G(s+1,0). Their absolute sum is bounded by twice the maximum absolute table value times y^8 times (max p)^(s+1), since the padded axis score is eight. Every price is strictly between zero and one. Summation and positivity of every combined mass therefore bound each E M by a constant independent of i,j.

After eight startup letters the history is uniform on 128 possibilities, independently of the next fair bit. Each of the 256 log prices therefore occurs with weight 1/256 in the unconditional mean. Startup contributes O(1). No independence between overlapping histories or between a history and the score is needed. At i=j=n the padded score is at least eight plus the unpadded score. Jensen gives

    γ₂ ≤ sum over all 256 entries of log(1/p) / (128 log y).

The old reciprocity rule is unnecessary because this expression retains the mean log price explicitly.

## Optional reconstruction of the unchanged input

This is a single simultaneous update, including on swap fixed points. Start from the published signed entries multiplied by 10^7. Use the base prices and the y in base.txt. Put S=10^16 and B=10^7. For every pair of masks compute the paired mass H and its integer residual R=SH−A, where A is an upper bound on S times the total outgoing cost. In each direction replace the coefficient price times y^Δ / 2 by its floor in units of 1/S, adding one unit when multiplying a positive signed value. This is an upper bound for either sign. Set T(m,n)=min(R,S(H−B)). Decrease the first entry at mask m by floor(min_n T(m,n)/(2S)) and the exchanged entry at n by floor(min_m T(m,n)/(2S)). At a fixed point the two descriptions agree. Use the old table throughout the sweep.

This leaves paired mass at least B and spends at most the available slack on each row since both changes together are bounded by T/S. Decreasing any signed child cannot increase the exact cost. The sweep is only a means of generating a table. The proof checks the resulting entries afresh. Its file format is four signed little-endian 64-bit entries per key. The input witness is 2,124,625,856 bytes, regenerated locally and checked against witness.sha256.

## Repeated integer updates

After the optional reconstruction the input SHA-256 is the first one in witness.sha256. The new construction uses S=10^18, B=10^7 and the same T as above. All prices in origin.txt and prices.txt have denominator 10^16, including the first entry y. Using origin.txt perform five simultaneous sweeps, each time subtracting

    floor(2 min_n T(m,n) / (5 S))

from the entry at mask m, and symmetrically for the exchanged entry. The program rejects negative residuals before this division. Each row spends at most four fifths of its residual and of its excess mass above B. Nonnegative coefficient bounds are monotone in each child even when the sign changes. Updated entries are range checked. The floor in sweep.log is only a diagnostic at the start of each sweep. A zero in that column means less than one unit at relative scale 10^-12, and need not denote equality. The proof checks the paired mass for positivity and all signed inequalities afresh at the final prices.

Then use middle.txt, also with denominator 10^16, for five further sweeps by exactly the same rule. This yields the previous ten-sweep input with SHA-256 beginning b392e786. Continue the reconstruction as follows.

1. At start.txt, perform 24 sweeps with the larger decrement floor(min_n T(m,n)/(2S)) in stride.cpp. This allows the pair to spend at most its full residual, capped by its excess mass above B. Taking both minima on the old table ensures every combined inequality survives, even when the minima for the two entries occur in different rows. A zero residual is allowed during generation.
2. Refit all prices and y. Use the exact values in restart.txt for 12 sweeps by damp.cpp with the two-fifths decrement above. Each batch begins by reading its input witness. Tables in all stages use identical key order and mask indexing.
3. The resulting jump.i64 is the input to the first four price batches. It has SHA-256 4da9cb71b7d77054be93cb20d8f0b9d20c820219e83ece7f747fba9680bee9a4. Run damp.cpp for 18 sweeps at price0.txt, then another 18 sweeps at price1.txt. Run stride.cpp for 22 sweeps at price2.txt, then 22 sweeps at price3.txt. All 80 updates are simultaneous, with the input to each sweep the result of the preceding one.
4. From batch4.i64 use price4.txt for 22 further full half-residual sweeps with stride.cpp. Then use 30 sweeps for each of batches 6 through 9 and 20 sweeps for each of batches 10 through 12. Batch i uses price(i−1).txt, in the form price5.txt for batch 6. These 202 additional sweeps all apply the same simultaneous rule. Each batch ends in a new joint price fit.
5. After the last fit freeze prices.txt. Each price file specifies y followed by the 256 prices, with common denominator 10^16. For the final parameters the claim depends on direct evaluation at every row.

The receipts in witness.sha256 are in construction order. The generator compares the digest and sweep diagnostics for each regenerated step. stride.log limits its diagnostic scan to relative residuals below 10^-9 and uses the same 10^-12 units. The proof uses the final inequalities directly.

## Reusing transitions

The accelerated generator cached.cpp records the eight possible child indices and carries once per exchange class. A normalized arm has one of three mask rules. When the dropped increment is one, the next mask is zero. Otherwise the dropped letter forces its own bit to one and the other bit is copied, exchanging the bit positions on a switch. This permits two table lookups per choice. A child fits in 26 bits. Word-sized multiplication of the signed entry and its rounded price is widened before multiplication.

The mass constraint for a fixed first mask minimizes over the opposite masks by taking the smallest opposite entry. This is exact because the minimum of the smaller of two functions equals the smaller of their minima. To divide the nonnegative minimum x by 2S, first take

    y=floor(floor(x/2^58) floor(2^122/(2S)) / 2^64).

The downward error before the outer floor is bounded by 2^58/(2S)+floor(x/2^58)/2^64. Here x≤2^59 S by the mass cap, so the error is less than one. The intermediate product is below 2^128. Exact remainder checks restore the quotient. The code includes a redundant second correction. On the first sweep of batch 6 the direct and accelerated programs produced byte-identical 2,124,625,856-byte tables. The comparison hashes appear in comparison.log.

The generator serves only to reproduce the final signed vector. The two independent final passes rebuild their own transitions and never consume this cache.

## New price search and checks

The original common rescaling is replaced by a joint search over y and all 256 prices. For discovery, linearize Q at the current prices and y. The derivatives for multiplicative increments on prices are their respective signed child terms. For a multiplicative increment on y, sum just the terms with carry one. Divide each inequality by H. Retain the most violated row for each ordered history pair among the swap representatives. Maximize the sum of price increments plus 128 times a fixed reference quotient (0.81674351906108) times the increment on y. This is proportional to an approximation to the first-order reduction in the log quotient. Accumulate cuts and solve again. Rounding, products of perturbations and numerical error are all handled by checking the resulting exact integers from scratch.

relative.cpp visits every orbit under swapping with a fresh normalization, including fixed points. It reconstructs absolute DP heights and uses relative mask indices. ordered.cpp tests both orientations with a carry scan and absolute masks. The former uses S=10^19, the latter 10^18. In both, for every term replace S p y^Δ/2 by its floor, adding one when multiplying a positive child. This bounds the cost from above for either sign. Each pass requires positive mass and a strictly positive gap. Both check closure and the padded seed. The largest total magnitude in an inequality is below 6·2^58·10^19, within signed 128 bits. Input magnitudes are checked before evaluation. The original construction has smaller scale and uses range checks too. The pricing input comes from arbitrary-precision integer division.

verify.py brackets the logarithms twice using 150 terms of the atanh and negative-log series on a 10^-38 grid. It bounds the geometric remainder by one grid unit and compensates for each floor. Both calculations put the proof quotient strictly between 0.816709446515714 and 0.816709446515715. These intervals concern the quotient alone. The comparison to the previous 0.816727094231866 display is strict.

## Direct product check

As a separate check of the price quotient, bracket.py sets Y=y^128 and P equal to the product of all 256 prices. At candidate n/q the sign of Y^n P^q − 1 determines which side of the quotient contains n/q. Both powers are evaluated together, splitting their exponents in half at each step. Every product is rounded both downward and upward at denominator 10^175. The split 1,1 uses the two separate base cases. The replay display supplies a starting interval only. Its signs are checked anew before bisection to 18 decimal places. The interval in bracket.log encloses the price quotient. Only its upper endpoint bounds the LCS constant from this argument.
